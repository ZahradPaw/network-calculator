#include "MainWindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), networkParams(this)
{
    ui->setupUi(this);
    ui->beginIPEdit->setText("127.0.0.1");
    ui->endIPEdit->setText("127.0.0.255");
    connect(ui->calculateButton, SIGNAL(clicked()), this, SLOT(calculateNetworkParams())); 
}

MainWindow::~MainWindow() {
    delete ui; 
}

void MainWindow::calculateNetworkParams() {
    // Расчет и вывод параметров сети
    QString beginIP = ui->beginIPEdit->text(); 
    QString endIP = ui->endIPEdit->text();

    if (!networkParams.isValidIP(beginIP) || !networkParams.isValidIP(endIP)) {
        QMessageBox::warning(this, 
            QString("Ошибка"), 
            QString("Неверный формат введеных IP-адресов"));
        return; 
    }

    networkParams.calculateParams(QHostAddress(beginIP), QHostAddress(endIP));

    ui->networkAddrLabel->setText(networkParams.getNetworkAddress());
    ui->broadcastLabel->setText(networkParams.getBroadcastAddress());
    ui->macLabel->setText(networkParams.getLocalMACAddress());
    ui->maskLabel->setText(networkParams.getSubnetMask());
}
