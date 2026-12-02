#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <iostream>
#include <string>
#include <fstream>
#include <unistd.h>
#include <string>
#include <fcntl.h>

#define DRIVER_FILE "/sys/class/simple_led/simple_led/simple_led"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    static int led_state = 1;
    const char* msg = nullptr;
    int file = open(DRIVER_FILE, O_RDWR);
    if(file < 0){
        std::cout <<"failed to open file\n" << std::endl;
    }
    else{
            if(led_state == 1){
                msg = "led on";
                write(file , msg, strlen(msg));
            }
            else{
                msg = "led off";
                write(file , msg, strlen(msg));
            }
        }
    ::close(file);
    led_state = !led_state;
}

