#include "NetworkParams.h"

NetworkParams::NetworkParams(QObject* parent) 
    : QObject(parent) {
}

NetworkParams::~NetworkParams() {
}

bool NetworkParams::isValidIP(const QString& ip) {
    // Проверка на корректность введеного IP
    QHostAddress addr(ip);
    return !addr.isNull() && addr.protocol() == QAbstractSocket::IPv4Protocol;
}

void NetworkParams::calculateParams(const QHostAddress& beginIP, const QHostAddress& endIP) {
    // Расчет всех параметров сети
    mask = calculateSubnetMask(beginIP, endIP);
    networkAddress = calculateNetworkAddress(beginIP, mask);
    broadcastAddress = calculateBroadcastAddress(beginIP, mask); 
}

QString NetworkParams::getNetworkAddress() {
    return networkAddress.toString();
}

QString NetworkParams::getBroadcastAddress() {
    return broadcastAddress.toString();
}

QString NetworkParams::getSubnetMask() {
    return mask.toString();
}

QString NetworkParams::getLocalMACAddress() {
    // Получение MAC-адреса текущей сети
    QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    QList<QNetworkAddressEntry> entries; 
    QHostAddress ip;
    QString mac = "-";

    for (const QNetworkInterface& interface : interfaces) {
        // Поиск активного Ethernet-интерфейса с MAC-адресом
        if (interface.isValid() &&
            !interface.hardwareAddress().isEmpty() &&
            (interface.flags() & QNetworkInterface::IsUp) &&
            !(interface.flags() & QNetworkInterface::IsLoopBack)) {
            
            // Проверка адреса интерфейса
            entries = interface.addressEntries();
            for (const QNetworkAddressEntry& entry : entries) {
                ip = entry.ip();

                if (ip.protocol() == QAbstractSocket::IPv4Protocol) {
                    mac = interface.hardwareAddress();
                    if (!mac.isEmpty())
                        return mac;
                }
            }
        }
    }
    return mac;
}

QHostAddress NetworkParams::calculateSubnetMask(const QHostAddress& beginIP, const QHostAddress& endIP) {
    // Вычисление маски сети
    quint32 bAddr = beginIP.toIPv4Address();
    quint32 eAddr = endIP.toIPv4Address();

    byte begin[4]{};
    byte end[4]{};

    // Перевод адрессов в байтовые массивы
    begin[0] = (bAddr >> 24) & 0xFF; 
    begin[1] = (bAddr >> 16) & 0xFF; 
    begin[2] = (bAddr >> 8) & 0xFF; 
    begin[3] = bAddr & 0xFF; 

    end[0] = (eAddr >> 24) & 0xFF;
    end[1] = (eAddr >> 16) & 0xFF;
    end[2] = (eAddr >> 8) & 0xFF;
    end[3] = eAddr & 0xFF;

    byte mask[4]{};

    bool edge = false;
    for (int i = 0; i < 4; ++i) {
        for (byte b = 128; b >= 1; b /= 2) {
            if (!edge && (begin[i] & b) == (end[i] & b))
                mask[i] |= b;
            else {
                edge = true;
                mask[i] = (byte)(mask[i] & ~b);
            }
        }
    }

    quint32 maskValue = (mask[0] << 24) | (mask[1] << 16) | (mask[2] << 8) | mask[3];

    return QHostAddress(maskValue);
}

QHostAddress NetworkParams::calculateNetworkAddress(const QHostAddress& ip, const QHostAddress& mask) {
    // Вычисление адреса сети
    quint32 ipAddr = ip.toIPv4Address();
    quint32 maskAddr = mask.toIPv4Address();
    return QHostAddress(ipAddr & maskAddr);
}

QHostAddress NetworkParams::calculateBroadcastAddress(const QHostAddress& ip, const QHostAddress& mask) {
    // Вычисление широковещательного адреса сети
    quint32 ipAddr = ip.toIPv4Address();
    quint32 maskAddr = mask.toIPv4Address();
    return QHostAddress(ipAddr | ~maskAddr);
}
