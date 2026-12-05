#include "filemanager.h"
#include "storageadvisor.h"
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QDateTime>
#include <QStandardPaths>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QDialog>
#include <QTextEdit>
#include <QDialogButtonBox>
#include <QFileIconProvider>
#include <QAbstractItemView>
#include <QStringList>
#include <QByteArray>
#include <QVariant>
#include <QPixmap>
#include <QIcon>
#include <QSizePolicy>
#include <QAction>

using namespace std;

FileManager::FileManager(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("File Manager");
    resize(1320, 740);
    setMinimumSize(1000, 540);
    setWindowIcon(QIcon(":/assets/title_folder.png"));

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    QFrame *sidebar = new QFrame;
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(184);
    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(14, 22, 14, 16);
    sideLayout->setSpacing(7);

    QLabel *sideTitle = new QLabel("File Manager");
    sideTitle->setObjectName("sideTitle");
    QLabel *places = new QLabel("Places");
    places->setObjectName("sideCaption");
    QPushButton *home = new QPushButton("Home");
    QPushButton *desktop = new QPushButton("Desktop");
    QPushButton *documents = new QPushButton("Documents");
    QPushButton *downloads = new QPushButton("Downloads");
    QPushButton *browse = new QPushButton("Browse folder...");

    home->setObjectName("home");
    desktop->setObjectName("desktop");
    documents->setObjectName("documents");
    downloads->setObjectName("downloads");
    home->setIcon(QIcon(":/assets/home_red.png"));
    desktop->setIcon(QIcon(":/assets/desktop_dark.png"));
    documents->setIcon(QIcon(":/assets/file_dark.png"));
    downloads->setIcon(QIcon(":/assets/download_dark.png"));
    browse->setIcon(QIcon(":/assets/folder_dark.png"));
    QPushButton *placesButtons[] = {home, desktop, documents, downloads};
    for (int i = 0; i < 4; i++)
        placesButtons[i]->setCheckable(true);

    sideLayout->addWidget(sideTitle);
    sideLayout->addSpacing(24);
    sideLayout->addWidget(places);
    sideLayout->addWidget(home);
    sideLayout->addWidget(desktop);
    sideLayout->addWidget(documents);
    sideLayout->addWidget(downloads);
    sideLayout->addSpacing(10);
    QFrame *separator = new QFrame;
    separator->setObjectName("separator");
    separator->setFixedHeight(1);
    sideLayout->addWidget(separator);
    sideLayout->addSpacing(8);
    sideLayout->addWidget(browse);
    sideLayout->addStretch();

    QWidget *content = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(content);
    layout->setContentsMargins(18, 5, 18, 12);
    layout->setSpacing(10);

    QLabel *title = new QLabel("Files and folders");
    title->setObjectName("title");
    QHBoxLayout *header = new QHBoxLayout;
    header->setSpacing(10);
    QLabel *folderIcon = new QLabel;
    folderIcon->setPixmap(QPixmap(":/assets/title_folder.png").scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    QFrame *titleLine = new QFrame;
    titleLine->setObjectName("titleLine");
    titleLine->setFixedSize(3, 32);
    QLabel *wave = new QLabel;
    wave->setObjectName("headerWave");
    wave->setFixedHeight(66);
    wave->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    QLabel *logo = new QLabel;
    logo->setPixmap(QPixmap(":/assets/ecu.png").scaled(178, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    logo->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    header->addWidget(folderIcon);
    header->addWidget(titleLine);
    header->addWidget(title);
    header->addWidget(wave, 1);
    header->addWidget(logo);
    layout->addLayout(header);

    QHBoxLayout *navigation = new QHBoxLayout;
    QPushButton *up = new QPushButton("Up");
    QPushButton *refresh = new QPushButton("Refresh");
    pathEdit = new QLineEdit;
    pathEdit->setPlaceholderText("Enter folder path");
    QPushButton *go = new QPushButton("Go");
    go->setObjectName("actionButton");
    refresh->setIcon(QIcon(":/assets/refresh_dark.png"));
    navigation->addWidget(up);
    navigation->addWidget(pathEdit, 1);
    navigation->addWidget(go);
    navigation->addWidget(refresh);
    layout->addLayout(navigation);

    QHBoxLayout *actions = new QHBoxLayout;
    QPushButton *newFile = new QPushButton("New file");
    QPushButton *newFolder = new QPushButton("New folder");
    QPushButton *open = new QPushButton("Open");
    QPushButton *rename = new QPushButton("Rename");
    QPushButton *copy = new QPushButton("Copy");
    QPushButton *remove = new QPushButton("Delete");
    QPushButton *actionButtons[] = {newFile, newFolder, open, rename, copy, remove};
    QStringList actionIcons = {"file", "folder", "open", "edit", "copy", "delete"};
    for (int i = 0; i < 6; i++)
    {
        actionButtons[i]->setObjectName("actionButton");
        actionButtons[i]->setIcon(QIcon(":/assets/" + actionIcons[i] + "_white.png"));
        actionButtons[i]->setIconSize(QSize(18, 18));
        actionButtons[i]->setMinimumWidth(110);
        actionButtons[i]->setMinimumHeight(35);
    }
    newFolder->setMinimumWidth(128);
    actions->setSpacing(8);
    actions->addWidget(newFile);
    actions->addWidget(newFolder);
    actions->addWidget(open);
    actions->addWidget(rename);
    actions->addWidget(copy);
    actions->addWidget(remove);
    QFrame *actionSeparator = new QFrame;
    actionSeparator->setObjectName("separator");
    actionSeparator->setFixedSize(1, 28);
    actions->addSpacing(4);
    actions->addWidget(actionSeparator);
    actions->addSpacing(4);
    QPushButton *advisor = new QPushButton("AI Storage Advisor");
    advisor->setObjectName("actionButton");
    advisor->setIcon(QIcon(":/assets/storage_white.png"));
    advisor->setIconSize(QSize(18, 18));
    advisor->setMinimumWidth(190);
    advisor->setMinimumHeight(35);
    actions->addWidget(advisor);
    actions->addStretch();
    layout->addLayout(actions);

    QHBoxLayout *searchRow = new QHBoxLayout;
    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Search in this folder...");
    searchEdit->setClearButtonEnabled(true);
    searchEdit->addAction(QIcon(":/assets/search_dark.png"), QLineEdit::LeadingPosition);
    QPushButton *edit = new QPushButton("Edit text");
    QPushButton *properties = new QPushButton("Properties");
    edit->setIcon(QIcon(":/assets/edit_dark.png"));
    properties->setIcon(QIcon(":/assets/properties_dark.png"));
    searchRow->addWidget(searchEdit, 1);
    searchRow->addWidget(edit);
    searchRow->addWidget(properties);
    layout->addLayout(searchRow);

    table = new QTableWidget(0, 4);
    table->setHorizontalHeaderLabels({"Name", "Type", "Size", "Date modified"});
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(27);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    layout->addWidget(table, 1);

    statusLabel = new QLabel;
    statusLabel->setObjectName("statusLabel");
    layout->addWidget(statusLabel);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content, 1);

    setStyleSheet(
        "QWidget { background: #F3F1F2; color: #242424; font-family: Segoe UI; font-size: 13px; }"
        "QFrame#sidebar { background: #EAE8E9; border-right: 1px solid #D9D5D7; }"
        "QFrame#sidebar QLabel { background: transparent; }"
        "QLabel#sideTitle { font-size: 19px; font-weight: bold; color: #801B23; }"
        "QLabel#sideCaption, QLabel#statusLabel { color: #666166; }"
        "QLabel#title { font-size: 25px; font-weight: bold; color: #202020; }"
        "QFrame#titleLine { background: #801B23; }"
        "QFrame#separator { background: #D1CCCF; }"
        "QLabel#headerWave { background-image: url(:/assets/header_wave.png); background-repeat: no-repeat; background-position: right center; }"
        "QPushButton { background: #FAFAFA; color: #242424; border: 1px solid #C7C3C5; border-radius: 4px; padding: 7px 12px; }"
        "QPushButton:hover { background: #F0E3E5; border-color: #B48B90; }"
        "QPushButton:pressed { background: #E6CED1; }"
        "QFrame#sidebar QPushButton { background: transparent; border: none; text-align: left; padding: 8px 10px; }"
        "QFrame#sidebar QPushButton:hover { background: #E5D6D8; }"
        "QFrame#sidebar QPushButton:checked { background: #E5BCC0; color: #801B23; font-weight: bold; }"
        "QPushButton#actionButton { background: #801B23; color: white; border: 1px solid #801B23; font-weight: 500; }"
        "QPushButton#actionButton:hover { background: #962C35; border-color: #962C35; }"
        "QPushButton#actionButton:pressed { background: #621018; border-color: #621018; }"
        "QLineEdit, QTextEdit { background: #FFFFFF; border: 1px solid #C7C3C5; border-radius: 4px; padding: 7px; selection-background-color: #801B23; selection-color: white; }"
        "QLineEdit:focus, QTextEdit:focus { border-color: #A7636A; }"
        "QTableWidget { background: #FFFFFF; alternate-background-color: #F0EFF0; border: 1px solid #CBC8CA; border-radius: 4px; selection-background-color: #E5BCC0; selection-color: #50151A; }"
        "QTableWidget::item { padding: 3px; }"
        "QHeaderView::section { background: #DEDCDE; color: #292929; border: none; border-bottom: 1px solid #CBC8CA; padding: 7px; font-weight: bold; }"
    );

    connect(home, &QPushButton::clicked, this, [this]() {
        goToFolder(QDir::homePath());
    });
    connect(desktop, &QPushButton::clicked, this, [this]() {
        goToFolder(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation));
    });
    connect(documents, &QPushButton::clicked, this, [this]() {
        goToFolder(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
    });
    connect(downloads, &QPushButton::clicked, this, [this]() {
        goToFolder(QStandardPaths::writableLocation(QStandardPaths::DownloadLocation));
    });
    connect(browse, &QPushButton::clicked, this, [this]() {
        QString path = QFileDialog::getExistingDirectory(this, "Choose folder", currentPath);
        if (!path.isEmpty())
            goToFolder(path);
    });
    connect(go, &QPushButton::clicked, this, [this]() {
        goToFolder(pathEdit->text());
    });
    connect(pathEdit, &QLineEdit::returnPressed, go, &QPushButton::click);
    connect(up, &QPushButton::clicked, this, &FileManager::goUp);
    connect(refresh, &QPushButton::clicked, this, &FileManager::loadFiles);
    connect(searchEdit, &QLineEdit::textChanged, this, &FileManager::loadFiles);
    connect(newFile, &QPushButton::clicked, this, &FileManager::createFile);
    connect(newFolder, &QPushButton::clicked, this, &FileManager::createFolder);
    connect(open, &QPushButton::clicked, this, &FileManager::openItem);
    connect(rename, &QPushButton::clicked, this, &FileManager::renameItem);
    connect(copy, &QPushButton::clicked, this, &FileManager::copyFile);
    connect(remove, &QPushButton::clicked, this, &FileManager::deleteItem);
    connect(advisor, &QPushButton::clicked, this, [this]() {
        StorageAdvisor dialog(currentPath, this);
        dialog.exec();
    });
    connect(edit, &QPushButton::clicked, this, &FileManager::editFile);
    connect(properties, &QPushButton::clicked, this, &FileManager::showProperties);
    connect(table, &QTableWidget::cellDoubleClicked, this, &FileManager::openItem);

    goToFolder(QDir::homePath());
}

void FileManager::loadFiles()
{
    QDir dir(currentPath);
    QFileInfoList files = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot,
                                            QDir::DirsFirst | QDir::Name | QDir::IgnoreCase);
    table->setRowCount(0);
    QFileIconProvider icons;
    QString search = searchEdit->text();

    for (int i = 0; i < files.size(); i++)
    {
        QFileInfo file = files[i];
        if (!file.fileName().contains(search, Qt::CaseInsensitive))
            continue;

        int row = table->rowCount();
        table->insertRow(row);
        QTableWidgetItem *name = new QTableWidgetItem(icons.icon(file), file.fileName());
        name->setData(Qt::UserRole, file.absoluteFilePath());
        table->setItem(row, 0, name);

        QString type = "File";
        if (file.isDir())
            type = "Folder";
        else if (!file.suffix().isEmpty())
            type = file.suffix().toUpper() + " file";

        QString size = "-";
        if (!file.isDir())
            size = QString::number(file.size()) + " B";

        table->setItem(row, 1, new QTableWidgetItem(type));
        table->setItem(row, 2, new QTableWidgetItem(size));
        table->setItem(row, 3, new QTableWidgetItem(file.lastModified().toString("dd MMM yyyy  HH:mm")));
    }
    statusLabel->setText(QString::number(table->rowCount()) + " items");
}

void FileManager::goToFolder(QString path)
{
    path = QDir::fromNativeSeparators(path.trimmed());
    if (path.isEmpty())
        return;

    if (QDir::isRelativePath(path))
        path = QDir(currentPath).absoluteFilePath(path);

    QDir dir(path);
    if (!dir.exists() || !QFileInfo(dir.absolutePath()).isReadable())
    {
        showError("Cannot open this folder.");
        pathEdit->setText(QDir::toNativeSeparators(currentPath));
        return;
    }

    currentPath = QDir::cleanPath(dir.absolutePath());
    QStringList placeNames = {"home", "desktop", "documents", "downloads"};
    QStringList placePaths = {QDir::homePath(),
                              QStandardPaths::writableLocation(QStandardPaths::DesktopLocation),
                              QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
                              QStandardPaths::writableLocation(QStandardPaths::DownloadLocation)};
    for (int i = 0; i < placeNames.size(); i++)
        findChild<QPushButton *>(placeNames[i])->setChecked(currentPath == QDir::cleanPath(placePaths[i]));
    pathEdit->setText(QDir::toNativeSeparators(currentPath));
    searchEdit->clear();
    loadFiles();
}

void FileManager::goUp()
{
    QDir dir(currentPath);
    if (dir.cdUp())
        goToFolder(dir.absolutePath());
}

QFileInfo FileManager::selectedFile()
{
    int row = table->currentRow();
    if (row < 0 || !table->item(row, 0) || !table->item(row, 0)->isSelected())
    {
        showError("Select a file or folder first.");
        return QFileInfo();
    }

    QFileInfo file(table->item(row, 0)->data(Qt::UserRole).toString());
    if (!file.exists() && !file.isSymLink())
    {
        showError("This item no longer exists.");
        loadFiles();
        return QFileInfo();
    }
    return file;
}

bool FileManager::validName(QString name)
{
    if (name.isEmpty() || name == "." || name == ".." || name.endsWith('.') || name.endsWith(' '))
        return false;

    QString invalid = "\\/:*?\"<>|";
    for (int i = 0; i < invalid.size(); i++)
    {
        if (name.contains(invalid[i]))
            return false;
    }
    return true;
}

void FileManager::openItem()
{
    QFileInfo file = selectedFile();
    if (file.filePath().isEmpty())
        return;

    if (file.isDir())
        goToFolder(file.absoluteFilePath());
    else if (!QDesktopServices::openUrl(QUrl::fromLocalFile(file.absoluteFilePath())))
        showError("Cannot open this file.");
}

void FileManager::createFile()
{
    bool ok;
    QString name = QInputDialog::getText(this, "New file", "File name:",
                                         QLineEdit::Normal, "New file.txt", &ok).trimmed();
    if (!ok)
        return;
    if (!validName(name))
    {
        showError("Invalid file name.");
        return;
    }

    QFile file(QDir(currentPath).filePath(name));
    if (!file.open(QIODevice::WriteOnly | QIODevice::NewOnly))
    {
        showError("Cannot create the file. Check its name and permissions.");
        return;
    }
    file.close();
    loadFiles();
}

void FileManager::createFolder()
{
    bool ok;
    QString name = QInputDialog::getText(this, "New folder", "Folder name:",
                                         QLineEdit::Normal, "New folder", &ok).trimmed();
    if (!ok)
        return;
    if (!validName(name) || !QDir(currentPath).mkdir(name))
    {
        showError("Cannot create the folder. Check its name and permissions.");
        return;
    }
    loadFiles();
}

void FileManager::renameItem()
{
    QFileInfo file = selectedFile();
    if (file.filePath().isEmpty())
        return;

    bool ok;
    QString name = QInputDialog::getText(this, "Rename", "New name:",
                                         QLineEdit::Normal, file.fileName(), &ok).trimmed();
    if (!ok || name == file.fileName())
        return;

    if (!validName(name) || !QDir(currentPath).rename(file.fileName(), name))
    {
        showError("Cannot rename this item.");
        return;
    }
    loadFiles();
}

void FileManager::copyFile()
{
    QFileInfo file = selectedFile();
    if (file.filePath().isEmpty())
        return;
    if (!file.isFile() || file.isSymLink())
    {
        showError("Select a regular file to copy.");
        return;
    }

    QString path = QFileDialog::getExistingDirectory(this, "Copy file to", currentPath);
    if (path.isEmpty())
        return;

    QString destination = QDir(path).filePath(file.fileName());
    if (!QFile::copy(file.absoluteFilePath(), destination))
    {
        showError("Cannot copy the file. A file with this name may already exist.");
        return;
    }
    loadFiles();
    QMessageBox::information(this, "Copy", "File copied successfully.");
}

void FileManager::deleteItem()
{
    QFileInfo file = selectedFile();
    if (file.filePath().isEmpty())
        return;

    if (file.isDir() && !file.isSymLink())
    {
        QDir dir(file.absoluteFilePath());
        if (!dir.entryList(QDir::AllEntries | QDir::Hidden | QDir::System | QDir::NoDotAndDotDot).isEmpty())
        {
            showError("Only empty folders can be deleted.");
            return;
        }
    }

    if (QMessageBox::question(this, "Delete item", "Permanently delete \"" + file.fileName() + "\"?",
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
        return;

    bool removed;
    if (file.isDir() && !file.isSymLink())
        removed = QDir(currentPath).rmdir(file.fileName());
    else
        removed = QFile::remove(file.absoluteFilePath());

    if (!removed)
        showError("Cannot delete this item.");
    loadFiles();
}

void FileManager::editFile()
{
    QFileInfo info = selectedFile();
    if (info.filePath().isEmpty())
        return;

    QStringList extensions = {"txt", "cpp", "h", "csv", "log", "md"};
    if (!info.isFile() || info.isSymLink() || !extensions.contains(info.suffix().toLower()))
    {
        showError("Select a supported text file: TXT, CPP, H, CSV, LOG or MD.");
        return;
    }
    if (info.size() > 1024 * 1024)
    {
        showError("The text file must be smaller than 1 MB.");
        return;
    }

    QFile file(info.absoluteFilePath());
    if (!file.open(QIODevice::ReadOnly))
    {
        showError("Cannot read this file.");
        return;
    }
    QByteArray data = file.readAll();
    if (file.error() != QFileDevice::NoError)
    {
        showError("Cannot read this file completely.");
        return;
    }
    file.close();

    QString original = QString::fromUtf8(data);
    if (data.contains('\0') || original.toUtf8() != data)
    {
        showError("Only UTF-8 text files can be edited.");
        return;
    }

    QDateTime modified = info.lastModified();
    QDialog dialog(this);
    dialog.setWindowTitle(info.fileName());
    dialog.resize(650, 450);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QTextEdit *editor = new QTextEdit;
    editor->setPlainText(original);
    QString initialText = editor->toPlainText();
    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    layout->addWidget(editor);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;
    if (editor->toPlainText() == initialText)
        return;

    if (QFileInfo(info.absoluteFilePath()).lastModified() != modified)
    {
        showError("The file changed while the editor was open. Reopen it before saving.");
        return;
    }

    QSaveFile output(info.absoluteFilePath());
    QString newText = editor->toPlainText();
    if (original.contains("\r\n"))
        newText.replace("\n", "\r\n");
    QByteArray newData = newText.toUtf8();
    if (!output.open(QIODevice::WriteOnly) || output.write(newData) != newData.size() || !output.commit())
    {
        showError("Cannot save this file.");
        return;
    }
    loadFiles();
}

void FileManager::showProperties()
{
    QFileInfo file = selectedFile();
    if (file.filePath().isEmpty())
        return;

    QString details = "Name: " + file.fileName();
    details += "\nLocation: " + QDir::toNativeSeparators(file.absoluteFilePath());
    if (file.isDir())
        details += "\nType: Folder";
    else
    {
        details += "\nType: File";
        details += "\nSize: " + QString::number(file.size()) + " bytes";
    }
    details += "\nModified: " + file.lastModified().toString("dd MMM yyyy HH:mm");
    details += file.isReadable() ? "\nReadable: Yes" : "\nReadable: No";
    details += file.isWritable() ? "\nWritable: Yes" : "\nWritable: No";

    QMessageBox box(this);
    box.setWindowTitle("Properties");
    box.setTextFormat(Qt::PlainText);
    box.setText(details);
    box.exec();
}

void FileManager::showError(QString message)
{
    QMessageBox box(this);
    box.setWindowTitle("File Manager");
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(Qt::PlainText);
    box.setText(message);
    box.exec();
}
