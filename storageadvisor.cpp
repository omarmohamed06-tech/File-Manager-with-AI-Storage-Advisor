#include "storageadvisor.h"
#include <QDir>
#include <QDirIterator>
#include <QDateTime>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QTableWidget>
#include <QHeaderView>
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QPixmap>
#include <QPainter>
#include <QColor>
#include <QPen>
#include <QFont>
#include <QNetworkReply>
#include <QProgressDialog>
#include <QApplication>
#include <QTimer>
#include <QFileIconProvider>
#include <QIcon>
#include <QStringList>
#include <QAbstractItemView>
#include <QtMath>

static QString categoryNames[] = {"Videos", "Documents", "Images", "Other"};
static QColor categoryColors[] = {QColor("#801B23"), QColor("#B96A71"),
                                  QColor("#939393"), QColor("#D8D8D8")};

StorageAdvisor::StorageAdvisor(QString path, QWidget *parent)
    : QDialog(parent), folderPath(path), api(this)
{
    setWindowTitle("AI Storage Advisor");
    setWindowIcon(QIcon(":/assets/storage_red.png"));
    setLayoutDirection(Qt::LeftToRight);
    resize(760, 690);
    setMinimumWidth(640);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(22, 16, 22, 16);
    layout->setSpacing(9);

    QHBoxLayout *header = new QHBoxLayout;
    QLabel *logo = new QLabel;
    logo->setPixmap(QPixmap(":/assets/ecu.png").scaled(142, 55, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    QLabel *title = new QLabel("AI Storage Advisor");
    title->setObjectName("advisorTitle");
    QLabel *icon = new QLabel;
    icon->setPixmap(QPixmap(":/assets/storage_red.png").scaled(25, 25, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    header->addWidget(logo);
    header->addStretch();
    header->addWidget(title);
    header->addWidget(icon);
    layout->addLayout(header);

    QFrame *line1 = new QFrame;
    line1->setObjectName("advisorLine");
    line1->setFixedHeight(1);
    layout->addWidget(line1);

    QLabel *selected = new QLabel("Selected folder: " + QDir::toNativeSeparators(folderPath));
    selected->setTextFormat(Qt::PlainText);
    selected->setWordWrap(true);
    selected->setAlignment(Qt::AlignRight);
    selected->setObjectName("advisorCaption");
    layout->addWidget(selected);

    QGridLayout *summary = new QGridLayout;
    QLabel *countTitle = new QLabel("Total files");
    QLabel *sizeTitle = new QLabel("Total size");
    countTitle->setObjectName("advisorCaption");
    sizeTitle->setObjectName("advisorCaption");
    countLabel = new QLabel("-");
    sizeLabel = new QLabel("-");
    countLabel->setObjectName("advisorNumber");
    sizeLabel->setObjectName("advisorSize");
    summary->addWidget(countTitle, 0, 0, Qt::AlignCenter);
    summary->addWidget(sizeTitle, 0, 1, Qt::AlignCenter);
    summary->addWidget(countLabel, 1, 0, Qt::AlignCenter);
    summary->addWidget(sizeLabel, 1, 1, Qt::AlignCenter);
    summary->setColumnStretch(0, 1);
    summary->setColumnStretch(1, 1);
    layout->addLayout(summary);

    QFrame *line2 = new QFrame;
    line2->setObjectName("advisorLine");
    line2->setFixedHeight(1);
    layout->addWidget(line2);

    QLabel *analysisTitle = new QLabel("Storage Analysis");
    analysisTitle->setObjectName("advisorSection");
    layout->addWidget(analysisTitle, 0, Qt::AlignRight);

    QHBoxLayout *analysis = new QHBoxLayout;
    QGridLayout *legend = new QGridLayout;
    legend->setHorizontalSpacing(12);
    legend->setVerticalSpacing(6);
    for (int i = 0; i < 4; i++)
    {
        QLabel *name = new QLabel(categoryNames[i]);
        QLabel *dot = new QLabel;
        dot->setFixedSize(12, 12);
        dot->setStyleSheet("background: " + categoryColors[i].name() + "; border-radius: 6px;");
        categorySize[i] = new QLabel("-");
        categoryPercent[i] = new QLabel("-");
        categoryPercent[i]->setObjectName("advisorPercent");
        legend->addWidget(categoryPercent[i], i, 0);
        legend->addWidget(categorySize[i], i, 1);
        legend->addWidget(name, i, 2, Qt::AlignRight);
        legend->addWidget(dot, i, 3, Qt::AlignVCenter);
    }
    legend->setColumnStretch(2, 1);
    analysis->addLayout(legend, 1);
    chart = new QLabel;
    chart->setFixedSize(160, 160);
    analysis->addWidget(chart);
    layout->addLayout(analysis);

    QFrame *line3 = new QFrame;
    line3->setObjectName("advisorLine");
    line3->setFixedHeight(1);
    layout->addWidget(line3);

    QLabel *largestTitle = new QLabel("Largest Files");
    largestTitle->setObjectName("advisorSection");
    layout->addWidget(largestTitle, 0, Qt::AlignRight);
    largestTable = new QTableWidget(0, 2);
    largestTable->setObjectName("largestFiles");
    largestTable->horizontalHeader()->hide();
    largestTable->verticalHeader()->hide();
    largestTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    largestTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    largestTable->verticalHeader()->setDefaultSectionSize(26);
    largestTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    largestTable->setSelectionMode(QAbstractItemView::NoSelection);
    largestTable->setShowGrid(false);
    largestTable->setFixedHeight(82);
    layout->addWidget(largestTable);

    QFrame *adviceBox = new QFrame;
    adviceBox->setObjectName("adviceBox");
    QVBoxLayout *adviceLayout = new QVBoxLayout(adviceBox);
    adviceLayout->setContentsMargins(12, 10, 12, 10);
    adviceTitle = new QLabel("AI Recommendations");
    adviceTitle->setObjectName("adviceTitle");
    advice = new QPlainTextEdit;
    advice->setObjectName("adviceText");
    advice->setReadOnly(true);
    advice->setMinimumHeight(80);
    advice->setMaximumHeight(120);
    adviceLayout->addWidget(adviceTitle);
    adviceLayout->addWidget(advice);
    layout->addWidget(adviceBox, 1);

    sendToAi = new QCheckBox("Send storage statistics to OpenAI for advice");
    sendToAi->setChecked(false);
    layout->addWidget(sendToAi);
    QLabel *note = new QLabel("Includes accessible files in subfolders. File names and contents stay on your computer.");
    note->setObjectName("advisorCaption");
    note->setWordWrap(true);
    layout->addWidget(note);

    QHBoxLayout *buttons = new QHBoxLayout;
    QPushButton *close = new QPushButton("Close");
    analyzeButton = new QPushButton("Analyze Again");
    analyzeButton->setObjectName("actionButton");
    analyzeButton->setMinimumWidth(135);
    buttons->addStretch();
    buttons->addWidget(close);
    buttons->addWidget(analyzeButton);
    layout->addLayout(buttons);

    setStyleSheet(
        "QDialog, QLabel, QCheckBox { background: #FFFFFF; color: #242424; }"
        "QCheckBox { spacing: 9px; }"
        "QCheckBox::indicator { width: 22px; height: 22px; border: none; background: transparent; }"
        "QCheckBox::indicator:unchecked { image: url(:/assets/checkbox_unchecked.png); }"
        "QCheckBox::indicator:checked { image: url(:/assets/checkbox_checked.png); }"
        "QCheckBox::indicator:unchecked:disabled { image: url(:/assets/checkbox_unchecked_disabled.png); }"
        "QCheckBox::indicator:checked:disabled { image: url(:/assets/checkbox_checked_disabled.png); }"
        "QLabel#advisorTitle { color: #801B23; font-size: 22px; font-weight: bold; }"
        "QLabel#advisorCaption { color: #666166; font-size: 12px; }"
        "QLabel#advisorNumber, QLabel#advisorSize { font-size: 26px; font-weight: bold; }"
        "QLabel#advisorSize { color: #801B23; }"
        "QLabel#advisorSection, QLabel#advisorPercent { font-weight: bold; }"
        "QLabel#advisorSection { font-size: 15px; }"
        "QFrame#advisorLine { background: #DEDCDE; }"
        "QFrame#adviceBox { background: #F3EDEF; border-radius: 6px; }"
        "QLabel#adviceTitle { background: transparent; color: #801B23; font-size: 15px; font-weight: bold; }"
        "QPlainTextEdit#adviceText { background: #F3EDEF; color: #242424; border: none; }"
        "QTableWidget#largestFiles { background: white; border: none; }"
        "QTableWidget#largestFiles::item { border-bottom: 1px solid #EAE8E9; padding: 2px; }"
        "QPushButton#actionButton:disabled { background: #BFA5A8; border-color: #BFA5A8; }"
    );

    connect(close, &QPushButton::clicked, this, &QDialog::reject);
    connect(analyzeButton, &QPushButton::clicked, this, &StorageAdvisor::analyze);
    connect(sendToAi, &QCheckBox::toggled, this, [this](bool checked) {
        if (checked)
            analyze();
    });
    QTimer::singleShot(0, this, &StorageAdvisor::analyze);
}

int StorageAdvisor::category(QString extension)
{
    QStringList videos = {"mp4", "avi", "mkv", "mov", "wmv", "webm", "m4v", "mpeg", "mpg", "3gp"};
    QStringList documents = {"pdf", "doc", "docx", "txt", "ppt", "pptx", "xls", "xlsx", "csv", "odt", "rtf", "md"};
    QStringList images = {"jpg", "jpeg", "png", "gif", "bmp", "webp", "svg", "tif", "tiff", "heic"};
    if (videos.contains(extension))
        return 0;
    if (documents.contains(extension))
        return 1;
    if (images.contains(extension))
        return 2;
    return 3;
}

QString StorageAdvisor::formatSize(qint64 size)
{
    double value = size;
    QStringList units = {"B", "KB", "MB", "GB", "TB", "PB"};
    int i = 0;
    while (value >= 1000 && i < units.size() - 1)
    {
        value /= 1000;
        i++;
    }
    return QString::number(value, 'f', i == 0 ? 0 : 1) + " " + units[i];
}

bool StorageAdvisor::scanFolder()
{
    totalSize = 0;
    totalFiles = 0;
    oldSize = 0;
    oldFiles = 0;
    largestCount = 0;
    for (int i = 0; i < 4; i++)
    {
        sizes[i] = 0;
        counts[i] = 0;
    }

    QDirIterator files(folderPath, QDir::Files | QDir::NoSymLinks | QDir::Hidden,
                       QDirIterator::Subdirectories);
    QProgressDialog progress("Scanning files...", "Cancel", 0, 0, this);
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(0);
    progress.show();
    QApplication::processEvents();
    QDateTime now = QDateTime::currentDateTime();

    while (files.hasNext())
    {
        if (progress.wasCanceled())
            return false;
        files.next();
        QFileInfo file = files.fileInfo();
        if (!file.isFile() || file.isSymLink())
            continue;
        qint64 size = file.size();
        int type = category(file.suffix().toLower());
        sizes[type] += size;
        counts[type]++;
        totalSize += size;
        totalFiles++;
        if (file.lastModified().isValid() && file.lastModified().daysTo(now) >= 365)
        {
            oldSize += size;
            oldFiles++;
        }

        int pos = largestCount;
        for (int i = 0; i < largestCount; i++)
        {
            if (size > largest[i].size())
            {
                pos = i;
                break;
            }
        }
        if (pos < 3)
        {
            if (largestCount < 3)
                largestCount++;
            for (int i = largestCount - 1; i > pos; i--)
                largest[i] = largest[i - 1];
            largest[pos] = file;
        }
        if (totalFiles % 128 == 0)
            QApplication::processEvents();
    }
    return !progress.wasCanceled();
}

void StorageAdvisor::drawChart()
{
    QPixmap picture(160, 160);
    picture.fill(Qt::transparent);
    QPainter painter(&picture);
    painter.setRenderHint(QPainter::Antialiasing);
    QRect ring(20, 20, 120, 120);
    QPen pen(QColor("#E9E7E8"), 24, Qt::SolidLine, Qt::FlatCap);
    painter.setPen(pen);
    painter.drawArc(ring, 0, 5760);

    if (totalSize > 0)
    {
        int start = 1440;
        qint64 sum = 0;
        int previous = 0;
        for (int i = 0; i < 4; i++)
        {
            sum += sizes[i];
            int end = qRound(5760.0 * sum / totalSize);
            int span = end - previous;
            if (span > 0)
            {
                pen.setColor(categoryColors[i]);
                painter.setPen(pen);
                painter.drawArc(ring, start, -span);
            }
            start -= span;
            previous = end;
        }
    }

    painter.setPen(QColor("#801B23"));
    QFont font("Segoe UI", 14, QFont::Bold);
    painter.setFont(font);
    painter.drawText(QRect(28, 58, 104, 28), Qt::AlignCenter, formatSize(totalSize));
    painter.setPen(QColor("#666166"));
    painter.setFont(QFont("Segoe UI", 8));
    painter.drawText(QRect(30, 85, 100, 20), Qt::AlignCenter, "Total size");
    painter.end();
    chart->setPixmap(picture);
}

void StorageAdvisor::showStatistics()
{
    countLabel->setText(QString::number(totalFiles));
    sizeLabel->setText(formatSize(totalSize));
    for (int i = 0; i < 4; i++)
    {
        double percent = 0;
        if (totalSize > 0)
            percent = 100.0 * sizes[i] / totalSize;
        categorySize[i]->setText(formatSize(sizes[i]));
        categoryPercent[i]->setText(QString::number(percent, 'f', 1) + "%");
    }
    drawChart();

    largestTable->setRowCount(largestCount);
    QFileIconProvider icons;
    for (int i = 0; i < largestCount; i++)
    {
        QTableWidgetItem *name = new QTableWidgetItem(icons.icon(largest[i]), largest[i].fileName());
        name->setToolTip(QDir::toNativeSeparators(largest[i].absoluteFilePath()));
        largestTable->setItem(i, 0, name);
        QTableWidgetItem *size = new QTableWidgetItem(formatSize(largest[i].size()));
        size->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        largestTable->setItem(i, 1, size);
    }
}

QString StorageAdvisor::statistics()
{
    QString data = "Accessible folder statistics:\nTotal files: " + QString::number(totalFiles)
                   + "\nTotal logical bytes: " + QString::number(totalSize) + "\n";
    for (int i = 0; i < 4; i++)
    {
        data += categoryNames[i] + ": " + QString::number(counts[i]) + " files, "
                + QString::number(sizes[i]) + " bytes\n";
    }
    data += "Files last modified at least 365 days ago: " + QString::number(oldFiles)
            + ", " + QString::number(oldSize) + " bytes\n";
    for (int i = 0; i < largestCount; i++)
    {
        int type = category(largest[i].suffix().toLower());
        data += "Large file " + QString::number(i + 1) + ": " + categoryNames[type]
                + ", " + QString::number(largest[i].size()) + " bytes\n";
    }
    return data;
}

QString StorageAdvisor::localAdvice()
{
    if (totalFiles == 0)
        return "No accessible regular files were found in this folder.";
    if (totalSize == 0)
        return "The scanned files contain no data bytes.";

    int max = 0;
    for (int i = 1; i < 4; i++)
    {
        if (sizes[i] > sizes[max])
            max = i;
    }
    QString text = categoryNames[max] + " account for "
                   + QString::number(100.0 * sizes[max] / totalSize, 'f', 1)
                   + "% of the scanned file size. Review the largest files before moving or deleting anything.";
    if (oldFiles > 0)
        text += " Files last modified over a year ago occupy " + formatSize(oldSize)
                + "; check whether they are still needed.";
    return text;
}

void StorageAdvisor::analyze()
{
    analyzeButton->setEnabled(false);
    sendToAi->setEnabled(false);
    adviceTitle->setText("Storage Recommendations");
    advice->setPlainText("Scanning the selected folder...");

    bool complete = scanFolder();
    showStatistics();
    if (!complete)
    {
        advice->setPlainText("Scan canceled. The displayed statistics are partial. Analyze again for a complete scan.");
        analyzeButton->setEnabled(true);
        sendToAi->setEnabled(true);
        return;
    }
    if (!sendToAi->isChecked())
    {
        adviceTitle->setText("Local Recommendations (offline)");
        advice->setPlainText(localAdvice());
        analyzeButton->setEnabled(true);
        sendToAi->setEnabled(true);
        return;
    }
    if (!api.hasKey())
    {
        adviceTitle->setText("Local Recommendations (AI not connected)");
        advice->setPlainText("Set OPENAI_API_KEY and restart the program.\n" + localAdvice());
        analyzeButton->setEnabled(true);
        sendToAi->setEnabled(true);
        return;
    }
    if (totalFiles == 0 || totalSize == 0)
    {
        adviceTitle->setText("Local Recommendations");
        advice->setPlainText(localAdvice());
        analyzeButton->setEnabled(true);
        sendToAi->setEnabled(true);
        return;
    }

    adviceTitle->setText("AI Recommendations");
    advice->setPlainText("Getting recommendations from OpenAI...");
    QNetworkReply *reply = api.send(statistics());
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        bool ok;
        QString result = api.readAdvice(reply, ok);
        if (ok)
            advice->setPlainText(result);
        else
        {
            adviceTitle->setText("Local Recommendations (AI unavailable)");
            advice->setPlainText(result + "\n" + localAdvice());
        }
        analyzeButton->setEnabled(true);
        sendToAi->setEnabled(true);
        reply->deleteLater();
    });
}
