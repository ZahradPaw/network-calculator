#pragma once 

#include "stdafx.h"

typedef unsigned char byte;

class NetworkParams : public QObject {
	Q_OBJECT

public:
	NetworkParams(QObject* parent = nullptr);
	~NetworkParams();
	bool isValidIP(const QString& ip);
	void calculateParams(const QHostAddress& beginIP, const QHostAddress& endIP);
	QString getNetworkAddress(); 
	QString getBroadcastAddress();
	QString getSubnetMask(); 
	QString getLocalMACAddress();

private:
	QHostAddress calculateSubnetMask(const QHostAddress& beginIP, const QHostAddress& endIP);
	QHostAddress calculateNetworkAddress(const QHostAddress& ip, const QHostAddress& mask);
	QHostAddress calculateBroadcastAddress(const QHostAddress& ip, const QHostAddress& mask);

	QHostAddress mask{}, networkAddress{}, broadcastAddress{};
};
