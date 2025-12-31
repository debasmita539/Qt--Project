#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QMessageBox>
#include<QFileDialog>
#include<QTransform>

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
    QString fileName = QFileDialog::getOpenFileName(this, "Open Image", "", "Images (*.png *.jpg *.bmp)");
    if(fileName.isEmpty()) return;

    originalPixmap.load(fileName);
    ui->label->setPixmap(originalPixmap);
    scaleFactor = 1.0;
}


void MainWindow::on_pushButton_2_clicked()
{
    if(originalPixmap.isNull()) return;
    scaleFactor *= 1.2;
    ui->label->setPixmap(originalPixmap.scaled(originalPixmap.size()*scaleFactor, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}


void MainWindow::on_pushButton_3_clicked()
{
    if(originalPixmap.isNull()) return;
    scaleFactor /= 1.2;
    ui->label->setPixmap(originalPixmap.scaled(originalPixmap.size()*scaleFactor, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}


void MainWindow::on_pushButton_4_clicked()
{
    if(originalPixmap.isNull()) return;
    QTransform transform;
    transform.rotate(-90);
    originalPixmap = originalPixmap.transformed(transform);
    updateImage();
}



void MainWindow::on_pushButton_5_clicked()
{
    if(originalPixmap.isNull()) return;
    QTransform transform;
    transform.rotate(90);
    originalPixmap = originalPixmap.transformed(transform);
    updateImage();
}


void MainWindow::on_pushButton_6_clicked()
{

 if(originalPixmap.isNull()) return;
QString fileName = QFileDialog::getSaveFileName(this, "Save Image", "", "PNG (*.png);;JPG (*.jpg)");
if(fileName.isEmpty()) return;

if(!originalPixmap.save(fileName))
    QMessageBox::warning(this, "Save Error", "Failed to save image!");

}
void MainWindow::updateImage()
{
    if(originalPixmap.isNull()) return;
    ui->label->setPixmap(originalPixmap.scaled(originalPixmap.size()*scaleFactor,
                                                    Qt::KeepAspectRatio,
                                                    Qt::SmoothTransformation));
}
