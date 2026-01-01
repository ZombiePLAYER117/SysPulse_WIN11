#include "MainWindow.h"
#include <QHeaderView>
#include <windows.h>      // Windows API 必备
#include <tlhelp32.h>    // 进程快照必备
#include <QScrollBar>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    this->setWindowTitle("SysPulse-Qt");
    this->resize(800, 600);
    // 在 MainWindow.cpp 的构造函数里
   
    this->setStyleSheet("QMainWindow { background-color: #2c95a0; }");
    // 1. UI 布局结构
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(centralWidget);
    centralWidget->setStyleSheet("QTableWidget { background-color: #FFC0CB; }");

    // 2. 初始化表格：3列 (名称, PID, 线程数)
    processTable = new QTableWidget(0, 3, this);
    processTable->setHorizontalHeaderLabels(QStringList() << "Process Name" << "PID" << "Threads");

    // 让表格自适应宽度，看起来更有 Win11 的那种铺满感
    processTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // 开启隔行变色
    processTable->setAlternatingRowColors(true);
    // 隐藏行表头（左边那个数字列）
    processTable->verticalHeader()->setVisible(false);

    layout->addWidget(processTable);
    setCentralWidget(centralWidget);

    // 3. 设置定时器：每 2 秒刷新一次数据
    refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &MainWindow::updateProcessInfo);
    refreshTimer->start(2000);

    // 初始化先刷一遍，别让用户看着白板
    updateProcessInfo();
}

void MainWindow::updateProcessInfo() {
    // 记录当前滚动条位置，防止刷新时页面乱跳
    int scrollPos = processTable->verticalScrollBar()->value();

    processTable->setRowCount(0); // 清空旧数据

    // 获取系统进程快照
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return;

    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(pe);

    if (Process32First(hSnap, &pe)) {
        int row = 0;
        do {
            processTable->insertRow(row);

            // 进程名 (需要从 WCHAR 转 QString)
            QString pName = QString::fromWCharArray(pe.szExeFile);
            // PID
            QString pId = QString::number(pe.th32ProcessID);
            // 线程数
            QString pThreads = QString::number(pe.cntThreads);

            processTable->setItem(row, 0, new QTableWidgetItem(pName));
            processTable->setItem(row, 1, new QTableWidgetItem(pId));
            processTable->setItem(row, 2, new QTableWidgetItem(pThreads));

            row++;
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap); // 必须关闭句柄，否则会内存泄漏！

    processTable->verticalScrollBar()->setValue(scrollPos);
}

MainWindow::~MainWindow() {
}