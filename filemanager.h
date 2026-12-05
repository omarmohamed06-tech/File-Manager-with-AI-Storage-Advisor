#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QWidget>
#include <QString>
#include <QFileInfo>

class QLineEdit;
class QTableWidget;
class QLabel;
class QPushButton;

class FileManager : public QWidget
{
private:
    QString currentPath;
    QLineEdit *pathEdit;
    QLineEdit *searchEdit;
    QTableWidget *table;
    QLabel *statusLabel;

    void loadFiles();
    void goToFolder(QString path);
    void goUp();
    QFileInfo selectedFile();
    bool validName(QString name);
    void openItem();
    void createFile();
    void createFolder();
    void renameItem();
    void copyFile();
    void deleteItem();
    void editFile();
    void showProperties();
    void showError(QString message);

public:
    FileManager(QWidget *parent = nullptr);
};

#endif
