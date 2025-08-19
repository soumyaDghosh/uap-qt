#include <QObject>
#include <qobject.h>
#include "quaparser.h"

QGeneric::QGeneric(const Generic &generic)
    : m_family(QString::fromStdString(generic.family)) {}

QDevice::QDevice(Device &device)
    : m_generic(new QGeneric(device))
    , m_model(QString::fromStdString(device.model))
    , m_brand(QString::fromStdString(device.brand)) {}

QAgent::QAgent(Agent &agent) 
    : m_generic(new QGeneric(agent))
    , m_major(QString::fromStdString(agent.major))
    , m_minor(QString::fromStdString(agent.minor))
    , m_patch(QString::fromStdString(agent.patch))
    , m_patchMinor(QString::fromStdString(agent.patch_minor)) {}

QString QAgent::toString() const {
    QString string;
    string.append(family());
    string.append(QChar::Space);
    string.append(toVersionString());
    return string;
}

QString QAgent::toVersionString() const {
    QString version;
    version.append(major().isEmpty() ? QStringLiteral("0") : major());
    version.append(QLatin1Char('.'));
    version.append(minor().isEmpty() ? QStringLiteral("0") : minor());
    version.append(QLatin1Char('.'));
    version.append(patch().isEmpty() ? QStringLiteral("0") : patch());
    return version;
}

QUserAgent::QUserAgent(UserAgent &userAgent)
    : m_device(new QDevice(userAgent.device))
    , m_browser(new QAgent(userAgent.browser))
    , m_os(new QAgent(userAgent.os))
    , m_agentString(QString::fromStdString(userAgent.ua_string)) {}

QString QUserAgent::toFullString() const {
    return m_browser->toString().append(QLatin1Char('/')).append(m_os->toString());
}


QUserAgentParser::QUserAgentParser(const QString &regexesFilePath)
: m_parser(regexesFilePath.toStdString()) {}

QUserAgent* QUserAgentParser::parse(const QString &userAgent) const noexcept {
    auto ua = m_parser.parse(userAgent.toStdString());
    return new QUserAgent(ua);
}

QDevice* QUserAgentParser::parseDevice(const QString &userAgent) const noexcept {
    auto device = m_parser.parse_device(userAgent.toStdString());
    return new QDevice(device);
}

QAgent* QUserAgentParser::parseOs(const QString &userAgent) const noexcept {
    auto os = m_parser.parse_os(userAgent.toStdString());
    return new QAgent(os);
}

QAgent* QUserAgentParser::parseBrowser(const QString &userAgent) const noexcept {
    auto browser = m_parser.parse_browser(userAgent.toStdString());
    return new QAgent(browser);
}

DeviceType QUserAgentParser::deviceType(const QString &userAgent) const noexcept {
    return m_parser.device_type(userAgent.toStdString());
}
