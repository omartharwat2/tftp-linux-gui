/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
