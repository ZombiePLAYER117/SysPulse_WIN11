#pragma once
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QTimer> // 包含定时器

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void updateProcessInfo(); // 自动刷新的槽函数

private:
    QTableWidget* processTable;
    QTimer* refreshTimer;      // 心跳定时器
};

#endif