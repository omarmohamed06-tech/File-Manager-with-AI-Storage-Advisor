#ifndef STORAGEADVISOR_H
#define STORAGEADVISOR_H

#include <QDialog>
#include <QFileInfo>
#include <QString>
#include "aiapiclient.h"

class QLabel;
class QPushButton;
class QTableWidget;
class QPlainTextEdit;
class QCheckBox;

class StorageAdvisor : public QDialog
{
private:
    QString folderPath;
    AiApiClient api;
    qint64 totalSize;
    qint64 totalFiles;
    qint64 sizes[4];
    qint64 counts[4];
    qint64 oldSize;
    qint64 oldFiles;
    QFileInfo largest[3];
    int largestCount;
    QLabel *sizeLabel;
    QLabel *countLabel;
    QLabel *chart;
    QLabel *categorySize[4];
    QLabel *categoryPercent[4];
    QTableWidget *largestTable;
    QLabel *adviceTitle;
    QPlainTextEdit *advice;
    QPushButton *analyzeButton;
    QCheckBox *sendToAi;

    int category(QString extension);
    QString formatSize(qint64 size);
    bool scanFolder();
    void showStatistics();
    void drawChart();
    QString statistics();
    QString localAdvice();
    void analyze();

public:
    StorageAdvisor(QString path, QWidget *parent = nullptr);
};

#endif
