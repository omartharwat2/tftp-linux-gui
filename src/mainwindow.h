/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QProcess>
#include <QProgressBar>
#include <QCheckBox>


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void browseClientFile();
    void browseServerFolder();
    void startClientPut();
    void onSaveServerClicked();
    void appendLog(const QString &msg);
    void readClientProcessOutput();
    void clientProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void clientProcessError(QProcess::ProcessError error);
    void refreshServerStatus();
    void toggleDarkMode();
    void readServerJournalOutput();

private:
    void setupUi();
    void applyTheme(bool dark);
    void checkDependencies();
    void loadServerConfig();
    void startServerLogMonitor();

    QWidget *createClientTab();
    QWidget *createServerTab();

    // UI Elements
    QTabWidget *tabWidget;
    QTextEdit *logConsole;
    QProgressBar *progressBar;
    QPushButton *themeToggleButton;

    // Client Elements
    QLineEdit *ipAddressInput;
    QLineEdit *fileInput;
    QPushButton *putButton;

    // Server Elements
    QLineEdit *folderInput;
    QCheckBox *secureCheck;
    QCheckBox *createCheck;
    QCheckBox *verboseCheck;
    QPushButton *saveServerButton;


    // Monitoring & Processes
    QProcess *clientProcess;
    QProcess *serverLogProcess;
    QTimer *statusTimer;
    bool lastServerState;
    bool isDarkMode;
};

#endif // MAINWINDOW_H
