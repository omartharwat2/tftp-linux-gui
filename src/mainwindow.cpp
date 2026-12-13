/*
 * Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
 * Licensed under the MIT License. See LICENSE file for details.
 * Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
 */

#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QFileInfo>
#include <QDateTime>
#include <QPalette>
#include <QStandardPaths>
#include <QDir>
#include <QSettings>
#include <QStatusBar>
#include <QProgressBar>
#include <QStyle>
#include <QTimer>
#include <QIcon>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      tabWidget(new QTabWidget(this)),
      logConsole(new QTextEdit(this)),
      progressBar(new QProgressBar(this)),
      themeToggleButton(new QPushButton(this)),
      ipAddressInput(new QLineEdit(this)),
      fileInput(new QLineEdit(this)),
      putButton(new QPushButton("Put", this)),
      folderInput(new QLineEdit(this)),
      secureCheck(new QCheckBox("Secure", this)),
      createCheck(new QCheckBox("Create", this)),
      verboseCheck(new QCheckBox("Verbose", this)),
      saveServerButton(new QPushButton("Save & Restart Service", this)),
      clientProcess(new QProcess(this)),
      serverLogProcess(new QProcess(this)),
      statusTimer(new QTimer(this)),
      lastServerState(false),
      isDarkMode(false)

{
    setupUi();
    checkDependencies();
    loadServerConfig();
    startServerLogMonitor();

    // Monitoring Timer (Every 3 seconds)
    connect(statusTimer, &QTimer::timeout, this, &MainWindow::refreshServerStatus);
    statusTimer->start(3000);
    refreshServerStatus(); // Initial check

    // Client process signals
    connect(clientProcess, &QProcess::readyReadStandardOutput, this, &MainWindow::readClientProcessOutput);
    connect(clientProcess, &QProcess::readyReadStandardError, this, &MainWindow::readClientProcessOutput);
    connect(clientProcess, &QProcess::finished, this, &MainWindow::clientProcessFinished);
    connect(clientProcess, &QProcess::errorOccurred, this, &MainWindow::clientProcessError);
}

MainWindow::~MainWindow()
{
    if (serverLogProcess->state() != QProcess::NotRunning) {
        serverLogProcess->terminate();
        if (!serverLogProcess->waitForFinished(1000)) {
            serverLogProcess->kill();
        }
    }
    if (clientProcess->state() != QProcess::NotRunning) {
        clientProcess->terminate();
        if (!clientProcess->waitForFinished(1000)) {
            clientProcess->kill();
        }
    }
}

void MainWindow::setupUi()
{
    this->setWindowTitle("TFTP Manager");
    this->setWindowIcon(QIcon(":/icon.png"));
    this->setMinimumSize(550, 420);
    this->resize(550, 420);

    QSettings settings("Vartoulo", "tftp-gui");
    isDarkMode = settings.value("darkMode", false).toBool();

    themeToggleButton->setObjectName("themeToggleButton");
    themeToggleButton->setCursor(Qt::PointingHandCursor);
    connect(themeToggleButton, &QPushButton::clicked, this, &MainWindow::toggleDarkMode);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    putButton->setObjectName("putButtonAction");
    putButton->setEnabled(false);

    // Update button state when inputs change
    auto updateBtnState = [this]() {
        bool hasIp = !ipAddressInput->text().trimmed().isEmpty();
        bool hasFile = !fileInput->text().trimmed().isEmpty();
        putButton->setEnabled(hasIp && hasFile && clientProcess->state() == QProcess::NotRunning);
    };
    connect(ipAddressInput, &QLineEdit::textChanged, updateBtnState);
    connect(fileInput, &QLineEdit::textChanged, updateBtnState);

    tabWidget->addTab(createClientTab(), "Client");
    tabWidget->addTab(createServerTab(), "Server");
    tabWidget->setCornerWidget(themeToggleButton, Qt::TopRightCorner);

    logConsole->setReadOnly(true);
    logConsole->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
    logConsole->setPlaceholderText("Logs will appear here...");

    QLabel *logLabel = new QLabel("Activity Log:", this);
    logLabel->setObjectName("logLabel");

    mainLayout->addWidget(tabWidget, 1);
    mainLayout->addWidget(logLabel);
    mainLayout->addWidget(logConsole, 1);

    setCentralWidget(centralWidget);

    // Setup Progress Bar in Status Bar
    progressBar->setRange(0, 100);
    progressBar->setTextVisible(true);
    progressBar->setFixedWidth(200);
    progressBar->setVisible(false);
    this->statusBar()->addPermanentWidget(progressBar);
    this->statusBar()->showMessage("Ready");

    applyTheme(isDarkMode);
}

void MainWindow::toggleDarkMode()
{
    isDarkMode = !isDarkMode;
    QSettings settings("Vartoulo", "tftp-gui");
    settings.setValue("darkMode", isDarkMode);
    applyTheme(isDarkMode);
}

void MainWindow::applyTheme(bool dark)
{
    if (dark) {
        themeToggleButton->setText("Light Mode");
        this->setStyleSheet(R"(
          QMainWindow, QDialog, QMessageBox { background-color: #121417; }
          QWidget {
              font-family: "Inter", "Segoe UI", sans-serif;
              font-size: 11pt;
              color: #E5E9F0;
          }
          QTabWidget::pane {
              border: 1px solid #2E3440;
              background: #1B1F26;
              border-top: none;
              border-radius: 0 0 4px 4px;
          }
          QTabBar::tab {
              background: #181B20;
              color: #9CA3AF;
              padding: 6px 16px;
              margin-right: 2px;
              border: 1px solid #2E3440;
              border-bottom: none;
              border-top-left-radius: 4px;
              border-top-right-radius: 4px;
              font-weight: 500;
          }
          QTabBar::tab:selected {
              background: #1B1F26;
              color: #60A5FA;
              border-top: 2px solid #3B82F6;
              font-weight: 600;
          }
          QTabBar::tab:hover:!selected {
              background: #232832;
              color: #E5E9F0;
          }
          QLineEdit, QSpinBox, QTextEdit {
              background: #14171C;
              color: #E5E9F0;
              border: 1px solid #3B4252;
              padding: 6px;
              border-radius: 4px;
          }
          QLineEdit:focus, QSpinBox:focus, QTextEdit:focus {
              border: 1px solid #3B82F6;
          }
          QPushButton {
              background: #232832;
              color: #E5E9F0;
              border: 1px solid #3B4252;
              padding: 4px 10px;
              border-radius: 4px;
              font-weight: 500;
              font-size: 10pt;
          }
          QPushButton:hover {
              background: #2E3440;
              border: 1px solid #4C566A;
          }
          QPushButton:pressed {
              background: #3B4252;
          }
          QPushButton:disabled {
              background-color: #181B20;
              border: 1px solid #252A34;
              color: #6B7280;
          }
          QPushButton#themeToggleButton {
              margin-bottom: 4px;
              padding: 4px 10px;
              font-size: 9.5pt;
          }
          QPushButton[primary="true"] {
              background: #2563EB;
              border: 1px solid #1D4ED8;
              color: #FFFFFF;
          }
          QPushButton[primary="true"]:hover {
              background: #1D4ED8;
          }
          QPushButton#putButtonAction, QPushButton[success="true"] {
              background: #16A34A;
              border: 1px solid #15803D;
              color: #FFFFFF;
          }
          QPushButton#putButtonAction:hover, QPushButton[success="true"]:hover {
              background: #15803D;
          }
          QPushButton#putButtonAction:disabled {
              background: #1B3B2B;
              border: 1px solid #1F4733;
              color: #6B7280;
          }
          QPushButton[danger="true"] {
              background: #DC2626;
              border: 1px solid #B91C1C;
              color: #FFFFFF;
          }
          QPushButton[danger="true"]:hover {
              background: #B91C1C;
          }
          QGroupBox {
              border: 1px solid #2E3440;
              border-radius: 8px;
              margin-top: 12px;
              color: #D8DEE9;
              font-weight: 600;
              background: #1B1F26;
          }
          QGroupBox::title {
              subcontrol-origin: margin;
              left: 12px;
              padding: 0 4px;
          }
          QLabel {
              color: #D8DEE9;
          }
          QLabel#logLabel {
              font-weight: bold;
              margin-top: 10px;
              color: #E5E9F0;
          }
          QLabel#infoNote {
              color: #9CA3AF;
              font-size: 10pt;
              font-style: italic;
          }
          QStatusBar {
              background: #181B20;
              color: #9CA3AF;
              border-top: 1px solid #2E3440;
          }
          QScrollBar:vertical {
              background: #14171C;
              width: 14px;
              border: none;
          }
          QScrollBar::handle:vertical {
              background: #3B4252;
              border-radius: 7px;
              min-height: 24px;
              margin: 2px;
          }
          QScrollBar::handle:vertical:hover {
              background: #4C566A;
          }
          QProgressBar {
              border: 1px solid #3B4252;
              border-radius: 8px;
              text-align: center;
              background-color: #14171C;
              color: #E5E9F0;
              height: 16px;
          }
          QProgressBar::chunk {
              background-color: #3B82F6;
              border-radius: 7px;
          }
          QCheckBox {
              spacing: 8px;
              color: #D8DEE9;
              font-weight: 500;
          }
          QCheckBox:disabled {
              color: #6B7280;
          }
          QCheckBox::indicator {
              width: 18px;
              height: 18px;
              border-radius: 4px;
              border: 2px solid #4C566A;
              background: #14171C;
              padding: 2px;
          }
          QCheckBox::indicator:hover {
              border-color: #60A5FA;
          }
          QCheckBox::indicator:checked {
              background-color: #2563EB;
              border-color: #3B82F6;
              image: url(data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0iI0ZGRkZGRiI+PHBhdGggZD0iTTEzLjg1NCAzLjY0NmExICAxIDAgMCAxIDAgMS40MTRsLTcgN2ExIDEgMCAwIDEtMS40MTQgMEwuMjg2IDcuNjRhMSAxIDAgMSAxIDEuNDE0LTEuNDE0bDUuMjkzIDUuMjkzIDYuMjkzLTYuMjkzYTEgMSAwIDAgMSAxLjQxNCAweiIvPjwvc3ZnPg==);
          }
          QCheckBox::indicator:disabled {
              background-color: #1F242D;
              border-color: #3B4252;
          }
          QCheckBox::indicator:checked:disabled {
              background-color: #1E3A5F;
              border-color: #2B4C7E;
              image: url(data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0iIzlDQTNBRiI+PHBhdGggZD0iTTEzLjg1NCAzLjY0NmExICAxIDAgMCAxIDAgMS40MTRsLTcgN2ExIDEgMCAwIDEtMS40MTQgMEwuMjg2IDcuNjRhMSAxIDAgMSAxIDEuNDE0LTEuNDE0bDUuMjkzIDUuMjkzIDYuMjkzLTYuMjkzYTEgMSAwIDAgMSAxLjQxNCAweiIvPjwvc3ZnPg==);
          }
        )");
    } else {
        themeToggleButton->setText("Dark Mode");
        // Modern Engineering Light Theme (from Minipro GUI)
        this->setStyleSheet(R"(
          QMainWindow, QDialog, QMessageBox { background-color: #F8F9FA; }
          QWidget {
              font-family: "Inter", "Segoe UI", sans-serif;
              font-size: 11pt;
              color: #212529;
          }
          QTabWidget::pane {
              border: 1px solid #DEE2E6;
              background: #FFFFFF;
              border-top: none;
              border-radius: 0 0 4px 4px;
          }
          QTabBar::tab {
              background: #F8F9FA;
              color: #6C757D;
              padding: 6px 16px;
              margin-right: 2px;
              border: 1px solid #DEE2E6;
              border-bottom: none;
              border-top-left-radius: 4px;
              border-top-right-radius: 4px;
              font-weight: 500;
          }
          QTabBar::tab:selected {
              background: #FFFFFF;
              color: #007BFF;
              border-top: 2px solid #007BFF;
              font-weight: 600;
          }
          QTabBar::tab:hover:!selected {
              background: #E9ECEF;
          }
          QLineEdit, QSpinBox, QTextEdit {
              background: #FFFFFF;
              color: #212529;
              border: 1px solid #CED4DA;
              padding: 6px;
              border-radius: 4px;
          }
          QLineEdit:focus, QSpinBox:focus, QTextEdit:focus {
              border: 1px solid #007BFF;
          }
          QPushButton {
              background: #F8F9FA;
              color: #212529;
              border: 1px solid #CED4DA;
              padding: 4px 10px;
              border-radius: 4px;
              font-weight: 500;
              font-size: 10pt;
          }
          QPushButton:hover {
              background: #E9ECEF;
              border: 1px solid #ADB5BD;
          }
          QPushButton:pressed {
              background: #DEE2E6;
          }
          QPushButton:disabled {
              background-color: #F8F9FA;
              border: 1px solid #E9ECEF;
              color: #ADB5BD;
          }
          QPushButton#themeToggleButton {
              margin-bottom: 4px;
              padding: 4px 10px;
              font-size: 9.5pt;
          }
          /* Primary Blue Action */
          QPushButton[primary="true"] {
              background: #007BFF;
              border: 1px solid #0069D9;
              color: #FFFFFF;
          }
          QPushButton[primary="true"]:hover {
              background: #0069D9;
          }
          /* Success Green Action */
          QPushButton#putButtonAction, QPushButton[success="true"] {
              background: #28A745;
              border: 1px solid #218838;
              color: #FFFFFF;
          }
          QPushButton#putButtonAction:hover, QPushButton[success="true"]:hover {
              background: #218838;
          }
          /* Danger Red Action */
          QPushButton[danger="true"] {
              background: #DC3545;
              border: 1px solid #C82333;
              color: #FFFFFF;
          }
          QPushButton[danger="true"]:hover {
              background: #C82333;
          }
          QGroupBox {
              border: 1px solid #DEE2E6;
              border-radius: 8px;
              margin-top: 12px;
              color: #495057;
              font-weight: 600;
              background: #FFFFFF;
          }
          QGroupBox::title {
              subcontrol-origin: margin;
              left: 12px;
              padding: 0 4px;
          }
          QLabel {
              color: #495057;
          }
          QLabel#logLabel {
              font-weight: bold;
              margin-top: 10px;
              color: #212529;
          }
          QLabel#infoNote {
              color: #6C757D;
              font-size: 10pt;
              font-style: italic;
          }
          QStatusBar {
              background: #F8F9FA;
              color: #495057;
              border-top: 1px solid #DEE2E6;
          }
          QScrollBar:vertical {
              background: #F8F9FA;
              width: 14px;
              border: none;
          }
          QScrollBar::handle:vertical {
              background: #DEE2E6;
              border-radius: 7px;
              min-height: 24px;
              margin: 2px;
          }
          QScrollBar::handle:vertical:hover {
              background: #ADB5BD;
          }
          QProgressBar {
              border: 1px solid #CED4DA;
              border-radius: 8px;
              text-align: center;
              background-color: #F8F9FA;
              height: 16px;
          }
          QProgressBar::chunk {
              background-color: #007BFF;
              border-radius: 7px;
          }
          QCheckBox {
              spacing: 8px;
              color: #495057;
              font-weight: 500;
          }
          QCheckBox::indicator {
              width: 18px;
              height: 18px;
              border-radius: 4px;
              border: 2px solid #CED4DA;
              background: #FFFFFF;
              padding: 2px;
          }
          QCheckBox::indicator:hover {
              border-color: #007BFF;
          }
          QCheckBox::indicator:checked {
              background-color: #FFFFFF;
              border-color: #007BFF;
              image: url(data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0iIzAwN0JGRiI+PHBhdGggZD0iTTEzLjg1NCAzLjY0NmExICAxIDAgMCAxIDAgMS40MTRsLTcgN2ExIDEgMCAwIDEtMS40MTQgMEwuMjg2IDcuNjRhMSAxIDAgMSAxIDEuNDE0LTEuNDE0bDUuMjkzIDUuMjkzIDYuMjkzLTYuMjkzYTEgMSAwIDAgMSAxLjQxNCAweiIvPjwvc3ZnPg==);
          }
          QCheckBox::indicator:disabled {
              background-color: #E9ECEF;
              border-color: #DEE2E6;
          }
        )");
    }
}

QWidget *MainWindow::createClientTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(tab);

    QGroupBox *groupBox = new QGroupBox("TFTP Client Configuration");
    QFormLayout *formLayout = new QFormLayout(groupBox);

    ipAddressInput->setPlaceholderText("e.g. 192.168.1.6");
    ipAddressInput->setText("192.168.1.6");

    QHBoxLayout *fileLayout = new QHBoxLayout();
    fileInput->setPlaceholderText("Select file to put...");
    QPushButton *browseBtn = new QPushButton("Browse");
    connect(browseBtn, &QPushButton::clicked, this, &MainWindow::browseClientFile);
    fileLayout->addWidget(fileInput);
    fileLayout->addWidget(browseBtn);

    formLayout->addRow("Device IP:", ipAddressInput);
    formLayout->addRow("File:", fileLayout);

    connect(putButton, &QPushButton::clicked, this, &MainWindow::startClientPut);

    layout->addWidget(groupBox);
    
    // Position button at the center bottom
    QHBoxLayout *btnCenterLayout = new QHBoxLayout();
    btnCenterLayout->addStretch();
    putButton->setMinimumWidth(120);
    btnCenterLayout->addWidget(putButton);
    btnCenterLayout->addStretch();
    
    layout->addLayout(btnCenterLayout);
    layout->addStretch();

    return tab;
}

QWidget *MainWindow::createServerTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(tab);

    QGroupBox *groupBox = new QGroupBox("System TFTP Server Configuration (/etc/default/tftpd-hpa)");
    QFormLayout *formLayout = new QFormLayout(groupBox);

    QHBoxLayout *folderLayout = new QHBoxLayout();
    folderInput->setPlaceholderText("e.g. /srv/tftp");
    QPushButton *browseBtn = new QPushButton("Browse");
    connect(browseBtn, &QPushButton::clicked, this, &MainWindow::browseServerFolder);
    folderLayout->addWidget(folderInput);
    folderLayout->addWidget(browseBtn);

    formLayout->addRow("Server Directory:", folderLayout);

    // Default states
    secureCheck->setChecked(true);
    secureCheck->setEnabled(false); // Always checked as requested
    createCheck->setChecked(true);
    verboseCheck->setChecked(true);

    QHBoxLayout *optionsLayout = new QHBoxLayout();
    optionsLayout->setContentsMargins(10, 5, 10, 5);
    optionsLayout->setSpacing(8);
    optionsLayout->addWidget(secureCheck);
    optionsLayout->addWidget(createCheck);
    optionsLayout->addWidget(verboseCheck);
    optionsLayout->addStretch();
    
    formLayout->addRow("Server Options:", optionsLayout);

    connect(saveServerButton, &QPushButton::clicked, this, &MainWindow::onSaveServerClicked);

    layout->addWidget(groupBox);

    
    QLabel *infoNote = new QLabel("Note: Saving changes will update directory permissions, system config, and restart tftpd-hpa.");
    infoNote->setObjectName("infoNote");
    infoNote->setWordWrap(true);
    layout->addWidget(infoNote);
    
    QHBoxLayout *btnCenterLayout = new QHBoxLayout();
    btnCenterLayout->addStretch();
    saveServerButton->setMinimumWidth(180);
    saveServerButton->setProperty("primary", true);
    btnCenterLayout->addWidget(saveServerButton);
    btnCenterLayout->addStretch();
    
    layout->addLayout(btnCenterLayout);
    layout->addStretch();

    return tab;
}

void MainWindow::checkDependencies()
{
    QString tftpPath = QStandardPaths::findExecutable("tftp");
    QString tftpdPath = QStandardPaths::findExecutable("in.tftpd", {"/usr/sbin", "/usr/local/sbin", "/sbin"});

    bool clientFound = !tftpPath.isEmpty();
    bool serverFound = !tftpdPath.isEmpty();

    // Check if it's actually tftp-hpa
    bool isHpa = false;
    if (clientFound) {
        QProcess check;
        check.start("tftp", {"-V"});
        check.waitForFinished();
        if (QString(check.readAllStandardError()).contains("tftp-hpa") || 
            QString(check.readAllStandardOutput()).contains("tftp-hpa")) {
            isHpa = true;
        }
    }

    QString missing;
    if (!clientFound) {
        missing += "- tftp (Client not found)\n";
    } else if (!isHpa) {
        missing += "- tftp-hpa (The installed 'tftp' is not the HPA version)\n";
    }
    
    if (!serverFound) missing += "- tftpd-hpa (Server: in.tftpd not found)\n";

    if (!missing.isEmpty()) {
        QMessageBox::warning(this, "Missing Dependencies", 
            "The following local dependencies were not found:\n\n" + missing + 
            "\nThe application requires tftp-hpa for client mode to work correctly.\n" +
            "Please install them (e.g. `sudo apt install tftp-hpa tftpd-hpa`)."
        );
    }
}

void MainWindow::appendLog(const QString &msg)
{
    QString timestamp = QDateTime::currentDateTime().toString("HH:mm:ss");
    logConsole->append(QString("[%1] %2").arg(timestamp, msg));
    logConsole->moveCursor(QTextCursor::End);
}

void MainWindow::browseClientFile()
{
    QSettings settings("Vartoulo", "tftp-gui");
    QString lastDir = settings.value("lastDir", QDir::homePath()).toString();
    
    QString fileName = QFileDialog::getOpenFileName(this, "Select File to Put", lastDir);
    if (!fileName.isEmpty()) {
        fileInput->setText(fileName);
        // Save the directory part
        settings.setValue("lastDir", QFileInfo(fileName).absolutePath());
    }
}

void MainWindow::browseServerFolder()
{
    QString dirName = QFileDialog::getExistingDirectory(this, "Select Server Root Directory");
    if (!dirName.isEmpty()) {
        folderInput->setText(dirName);
    }
}

void MainWindow::startClientPut()
{
    QString ip = ipAddressInput->text().trimmed();
    QString file = fileInput->text().trimmed();

    if (ip.isEmpty() || file.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please provide both an IP address and a file.");
        return;
    }

    if (clientProcess->state() != QProcess::NotRunning) {
        QMessageBox::warning(this, "Error", "A client operation is already running.");
        return;
    }

    QFileInfo fileInfo(file);
    if (!fileInfo.exists()) {
        QMessageBox::warning(this, "Error", "The selected file does not exist.");
        return;
    }

    // Set working directory to the file's folder so we can use just the filename
    // Command: tftp <device_ip> -m binary -c put <filename>
    QStringList args;
    args << ip << "-m" << "binary" << "-c" << "put" << fileInfo.fileName();

    appendLog("-> Executing: tftp " + args.join(" "));
    clientProcess->setWorkingDirectory(fileInfo.absolutePath());
    
    progressBar->setRange(0, 0); // Indeterminate pulsing
    progressBar->setVisible(true);
    this->statusBar()->showMessage("Putting file...");
    
    clientProcess->start("tftp", args);
    putButton->setEnabled(false);
}

static QString stripQuotes(const QString &value)
{
    QString v = value.trimmed();
    if (v.length() >= 2 && ((v.startsWith('"') && v.endsWith('"')) || (v.startsWith('\'') && v.endsWith('\'')))) {
        return v.mid(1, v.length() - 2);
    }
    return v;
}

static bool hasTftpOption(const QString &options, const QString &longFlag, QChar shortFlag)
{
    const QStringList tokens = options.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    for (const QString &tok : tokens) {
        if (tok == longFlag) {
            return true;
        }
        if (longFlag == "--verbose" && tok.startsWith("--verbosity")) {
            return true;
        }
        if (tok.startsWith('-') && !tok.startsWith("--") && tok.contains(shortFlag)) {
            return true;
        }
    }
    return false;
}

static QString shellQuote(const QString &arg)
{
    QString escaped = arg;
    escaped.replace('\'', "'\\''");
    return "'" + escaped + "'";
}

void MainWindow::loadServerConfig()
{
    QFile file("/etc/default/tftpd-hpa");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.startsWith('#') || line.isEmpty()) {
                continue;
            }
            if (line.startsWith("TFTP_DIRECTORY=")) {
                QString path = stripQuotes(line.section('=', 1));
                folderInput->setText(path);
                appendLog("System Config Loaded (Directory): " + path);
            } else if (line.startsWith("TFTP_OPTIONS=")) {
                QString options = stripQuotes(line.section('=', 1));
                createCheck->setChecked(hasTftpOption(options, "--create", 'c'));
                verboseCheck->setChecked(hasTftpOption(options, "--verbose", 'v'));
                secureCheck->setChecked(true); // Always checked
                appendLog("System Config Loaded (Options): " + options);
            }
        }
        file.close();
    }
}


void MainWindow::onSaveServerClicked()
{
    QString folder = folderInput->text().trimmed();
    if (folder.isEmpty() || folder == "/") {
        QMessageBox::warning(this, "Error", "Please select a valid server directory.");
        return;
    }

    // 1. Construct full config content
    QStringList options;
    if (secureCheck->isChecked()) options << "--secure";
    if (createCheck->isChecked()) options << "--create";
    if (verboseCheck->isChecked()) options << "--verbose";

    QString configContent = QString(
        "# /etc/default/tftpd-hpa\n\n"
        "TFTP_USERNAME=\"tftp\"\n"
        "TFTP_DIRECTORY=\"%1\"\n"
        "TFTP_ADDRESS=\":69\"\n"
        "TFTP_OPTIONS=\"%2\"\n"
    ).arg(folder, options.join(" "));

    // 2. Write to a temporary file
    QString tempPath = QDir::tempPath() + "/tftpd-hpa.tmp";
    QFile tempFile(tempPath);
    if (tempFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QTextStream out(&tempFile);
        out << configContent;
        tempFile.close();
        appendLog("Temporary config written to: " + tempPath);
        appendLog("Content:\n" + configContent);
    } else {
        appendLog("Error: Could not create temporary config file.");
        return;
    }

    // 3. Use pkexec to ensure directory permissions for tftp user, apply config, and restart
    appendLog("-> Applying changes and restarting tftpd-hpa service...");
    QString quotedFolder = shellQuote(folder);
    QString quotedTemp = shellQuote(tempPath);
    QString script = QString(
        "mkdir -p %1 && "
        "chgrp -R tftp %1 && "
        "chmod -R g+rwX,o+rX %1 && "
        "cp %2 /etc/default/tftpd-hpa && "
        "systemctl restart tftpd-hpa && "
        "echo 'OP_SUCCESS'"
    ).arg(quotedFolder, quotedTemp);

    QString cmd = "pkexec";
    QStringList args;
    args << "bash" << "-c" << script;

    QProcess *proc = new QProcess(this);
    saveServerButton->setEnabled(false);
    connect(proc, &QProcess::finished, [this, proc](int exitCode, QProcess::ExitStatus exitStatus) {
        saveServerButton->setEnabled(true);
        if (exitStatus == QProcess::NormalExit && exitCode == 0) {
            appendLog("<- Changes applied and service restarted successfully.");
            refreshServerStatus();
        } else {
            appendLog(QString("<- Operation failed with exit code: %1").arg(exitCode));
            if (exitCode == 126 || exitCode == 127) {
                QMessageBox::warning(this, "Service Update", "Authentication was cancelled or pkexec is unavailable.");
            } else {
                QMessageBox::warning(this, "Service Update", QString("Failed to update tftpd-hpa (exit code %1). Please check Activity Log.").arg(exitCode));
            }
        }
        proc->deleteLater();
    });
    proc->setProcessChannelMode(QProcess::MergedChannels);
    connect(proc, &QProcess::readyReadStandardOutput, [this, proc]() {
        QString output = QString(proc->readAllStandardOutput()).trimmed();
        if (output.contains("OP_SUCCESS")) {
            appendLog("<- System confirmed: Operation Successful.");
        }
        if (!output.isEmpty()) {
            appendLog("Process Output: " + output);
        }
    });
    appendLog("-> Executing: " + cmd + " " + args.join(" "));
    proc->start(cmd, args);
}

void MainWindow::startServerLogMonitor()
{
    QString journalctlPath = QStandardPaths::findExecutable("journalctl");
    if (journalctlPath.isEmpty()) {
        return;
    }
    serverLogProcess->setProcessChannelMode(QProcess::MergedChannels);
    connect(serverLogProcess, &QProcess::readyReadStandardOutput, this, &MainWindow::readServerJournalOutput);
    serverLogProcess->start(journalctlPath, {"-t", "in.tftpd", "-f", "-n", "0", "-o", "cat"});
}

void MainWindow::readServerJournalOutput()
{
    const QString output = QString::fromUtf8(serverLogProcess->readAllStandardOutput()).trimmed();
    if (output.isEmpty()) {
        return;
    }
    const QStringList lines = output.split('\n', Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        appendLog("[Server] " + line.trimmed());
    }
}

void MainWindow::refreshServerStatus()
{
    QProcess *check = new QProcess(this);
    connect(check, &QProcess::finished, [this, check](int exitCode) {
        bool active = (exitCode == 0);
        if (active != lastServerState) {
            lastServerState = active;
            appendLog(QString("Server State Change: %1").arg(active ? "ACTIVE" : "INACTIVE"));
        }
        check->deleteLater();
    });
    check->start("systemctl", {"is-active", "tftpd-hpa"});
}

void MainWindow::clientProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    putButton->setEnabled(true);
    progressBar->setVisible(false);
    progressBar->setRange(0, 100);
    
    if (exitStatus == QProcess::CrashExit) {
        appendLog("<- Client execution crashed.");
        this->statusBar()->showMessage("Client execution crashed", 5000);
    } else if (exitCode != 0) {
        appendLog(QString("<- Client failed with code %1.").arg(exitCode));
        this->statusBar()->showMessage("Put failed", 5000);
    } else {
        appendLog("<- Client finished successfully.");
        this->statusBar()->showMessage("Put successful", 5000);
    }
}

void MainWindow::clientProcessError(QProcess::ProcessError error)
{
    putButton->setEnabled(true);
    appendLog(QString("<- Client Error: %1").arg(clientProcess->errorString()));
}

void MainWindow::readClientProcessOutput()
{
    QByteArray out = clientProcess->readAllStandardOutput();
    QByteArray err = clientProcess->readAllStandardError();
    if (!out.isEmpty()) appendLog(QString(out).trimmed());
    if (!err.isEmpty()) appendLog(QString(err).trimmed());
}
