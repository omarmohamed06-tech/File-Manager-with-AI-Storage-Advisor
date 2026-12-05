#include "aiapiclient.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QByteArray>
#include <QtGlobal>

AiApiClient::AiApiClient(QObject *parent) : QObject(parent)
{
}

bool AiApiClient::hasKey()
{
    return !qgetenv("OPENAI_API_KEY").trimmed().isEmpty();
}

QNetworkReply *AiApiClient::send(QString statistics)
{
    QString model = QString::fromUtf8(qgetenv("OPENAI_MODEL")).trimmed();
    if (model.isEmpty())
        model = "gpt-6-luna";

    QNetworkRequest request(QUrl("https://api.openai.com/v1/chat/completions"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", "Bearer " + qgetenv("OPENAI_API_KEY").trimmed());
    request.setTransferTimeout(45000);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);

    QJsonObject system;
    system["role"] = "system";
    system["content"] = "You are a storage advisor in a desktop file manager. "
                        "Use only the supplied statistics. Give two or three short practical sentences in English. "
                        "Do not invent file names or assume old files are unnecessary. "
                        "Recommend reviewing files or backing them up before any removal. "
                        "Never suggest automatically deleting files. Use plain text, no markdown.";

    QJsonObject user;
    user["role"] = "user";
    user["content"] = statistics;

    QJsonArray messages;
    messages.append(system);
    messages.append(user);

    QJsonObject body;
    body["model"] = model;
    body["messages"] = messages;
    body["max_completion_tokens"] = 400;
    body["store"] = false;
    if (model.startsWith("gpt-6"))
        body["reasoning_effort"] = "none";

    return network.post(request, QJsonDocument(body).toJson());
}

QString AiApiClient::readAdvice(QNetworkReply *reply, bool &ok)
{
    ok = false;
    int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (reply->error() != QNetworkReply::NoError || status < 200 || status >= 300)
    {
        if (status == 401 || status == 403)
            return "Check your API key and model access.";
        if (status == 429)
            return "Check your API quota, billing or rate limit.";
        if (status == 400 || status == 404)
            return "Check your OpenAI model setting (OPENAI_MODEL).";
        return "Could not connect to the AI service. Check your internet connection and Qt SSL support.";
    }

    QJsonObject result = QJsonDocument::fromJson(reply->readAll()).object();
    QJsonArray choices = result.value("choices").toArray();
    if (choices.isEmpty())
        return "The AI service returned no advice.";

    QString advice = choices.at(0).toObject().value("message").toObject()
                         .value("content").toString().trimmed();
    if (advice.isEmpty())
        return "The AI service returned an empty response.";

    ok = true;
    return advice;
}
