#ifndef AIAPICLIENT_H
#define AIAPICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QString>

class QNetworkReply;

class AiApiClient : public QObject
{
private:
    QNetworkAccessManager network;

public:
    AiApiClient(QObject *parent = nullptr);
    bool hasKey();
    QNetworkReply *send(QString statistics);
    QString readAdvice(QNetworkReply *reply, bool &ok);
};

#endif
