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

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      tabWidget(new QTabWidget(this)),
      logConsole(new QTextEdit(this)),
      progressBar(new QProgressBar(this)),
      ipAddressInput(new QLineEdit(this)),
      fileInput(new QLineEdit(this)),
      putButton(new QPushButton("Put", this)),
      folderInput(new QLineEdit(this)),
      secureCheck(new QCheckBox("Secure", this)),
      createCheck(new QCheckBox("Create", this)),
      verboseCheck(new QCheckBox("Verbose", this)),
      saveServerButton(new QPushButton("Save & Restart Service", this)),
      clientProcess(new QProcess(this)),
      statusTimer(new QTimer(this)),
      lastServerState(false)

{
    setupUi();
    checkDependencies();
    loadServerConfig();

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
}

void MainWindow::setupUi()
{
    this->setWindowTitle("TFTP Manager");
    this->setWindowIcon(QIcon(":/icon.png"));
    this->setMinimumSize(550, 400);
    this->resize(550, 400);

    // Modern Engineering Light Theme (from Minipro GUI)
    this->setStyleSheet(R"(
      QMainWindow { background-color: #F8F9FA; }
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

    logConsole->setReadOnly(true);
    logConsole->setTextInteractionFlags(Qt::NoTextInteraction);
    logConsole->setPlaceholderText("Logs will appear here...");
    
    QLabel *logLabel = new QLabel("Activity Log:", this);
    logLabel->setStyleSheet("font-weight: bold; margin-top: 10px;");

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

    
    QLabel *infoNote = new QLabel("Note: Saving changes will update system config and restart the tftpd-hpa service.");
    infoNote->setStyleSheet("color: #6c757d; font-size: 10pt; font-style: italic;");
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

void MainWindow::loadServerConfig()
{
    QFile file("/etc/default/tftpd-hpa");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.startsWith("TFTP_DIRECTORY=")) {
                QString path = line.section('=', 1).trimmed();
                if (path.startsWith('"') && path.endsWith('"')) {
                    path = path.mid(1, path.length() - 2);
                }
                folderInput->setText(path);
                appendLog("System Config Loaded (Directory): " + path);
            } else if (line.startsWith("TFTP_OPTIONS=")) {
                QString options = line.section('=', 1).trimmed();
                if (options.startsWith('"') && options.endsWith('"')) {
                    options = options.mid(1, options.length() - 2);
                }
                createCheck->setChecked(options.contains("--create"));
                verboseCheck->setChecked(options.contains("--verbose"));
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
    if (folder.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select a server directory.");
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
        "TFTP_ADDRESS=\"0.0.0.0:69\"\n"
        "TFTP_OPTIONS=\"%2\"\n"
    ).arg(folder, options.join(" "));

    // 2. Write to a temporary file
    QString tempPath = QDir::tempPath() + "/tftpd-hpa.tmp";
    QFile tempFile(tempPath);
    if (tempFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&tempFile);
        out << configContent;
        tempFile.close();
        appendLog("Temporary config written to: " + tempPath);
        appendLog("Content:\n" + configContent);
    } else {
        appendLog("Error: Could not create temporary config file.");
        return;
    }


    // 3. Use pkexec to apply changes and restart
    appendLog("-> Applying changes and restarting tftpd-hpa service...");
    QString cmd = "pkexec";
    QStringList args;
    args << "bash" << "-c" << QString("cp %1 /etc/default/tftpd-hpa && systemctl restart tftpd-hpa && echo 'OP_SUCCESS'").arg(tempPath);
    
    QProcess *proc = new QProcess(this);
    connect(proc, &QProcess::finished, [this, proc](int exitCode, QProcess::ExitStatus exitStatus) {
        if (exitStatus == QProcess::NormalExit && exitCode == 0) {
            appendLog("<- Changes applied and service restarted successfully.");
        } else {
            appendLog(QString("<- Operation finished with exit code: %1").arg(exitCode));
            // Only show error if it's not a common false positive
            if (exitCode != 0 && exitCode != 1) { 
                QMessageBox::warning(this, "Service Update", QString("System returned exit code %1. Please check logs.").arg(exitCode));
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
        appendLog("Process Output: " + output);
    });
    appendLog("-> Executing: " + cmd + " " + args.join(" "));
    proc->start(cmd, args);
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
