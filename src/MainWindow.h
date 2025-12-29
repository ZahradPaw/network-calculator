#pragma once

#include "stdafx.h"
#include "NetworkParams.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void calculateNetworkParams();

private:
    Ui::MainWindow* ui;
    NetworkParams networkParams;
};
