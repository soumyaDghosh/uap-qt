#pragma once

#include <QObject>
#include <QDebug>
#include <uap-cpp/UaParser>

using namespace uap_cpp;

class QGeneric : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString family MEMBER m_family CONSTANT FINAL)

public:
    QGeneric() = default;
    explicit QGeneric(const Generic &generic);
    QString family() const { return m_family; }

private:
    QString m_family;
};
Q_DECLARE_METATYPE(QGeneric)

class QDevice : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString model MEMBER m_model CONSTANT FINAL)
    Q_PROPERTY(QString brand MEMBER m_brand CONSTANT FINAL)

public:
    QDevice() = default;
    explicit QDevice(Device &device);
    QString model() const { return m_model; }
    QString brand() const { return m_brand; }
    QString family() const { return m_generic->family(); }

private:
    QString m_model;
    QString m_brand;
    QGeneric* m_generic;
};
Q_DECLARE_METATYPE(QDevice)

class QAgent : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString major MEMBER m_major)
    Q_PROPERTY(QString minor MEMBER m_minor)
    Q_PROPERTY(QString patch MEMBER m_patch)
    Q_PROPERTY(QString patch_minor MEMBER m_patchMinor)

public:
    QAgent() = default;
    explicit QAgent(Agent &agent);
    
    QString toString() const;
    QString toVersionString() const;

    QString major() const { return m_major; }
    QString minor() const { return m_minor; }
    QString patch() const { return m_patch; }
    QString patchMinor() const { return m_patchMinor; }
    QString family() const { return m_generic->family(); }

private:
    QString m_major;
    QString m_minor;
    QString m_patch;
    QString m_patchMinor;
    QGeneric* m_generic;
};
Q_DECLARE_METATYPE(QAgent)

class QUserAgent : public QObject {
    Q_OBJECT
    Q_PROPERTY(QDevice* device MEMBER m_device CONSTANT FINAL)
    Q_PROPERTY(QAgent* os MEMBER m_os CONSTANT FINAL)
    Q_PROPERTY(QAgent* browser MEMBER m_browser CONSTANT FINAL)
    Q_PROPERTY(bool isSpider READ isSpider CONSTANT FINAL)

public:
    QUserAgent() = default;
    explicit QUserAgent(UserAgent &userAgent);

    QDevice* device() const { return m_device; }
    QAgent* os() const { return m_os; }
    QAgent* browser() const { return m_browser; }
    QString agentString() const { return m_agentString; }

    QString toFullString() const;

    bool isSpider() const { return m_device->family() == QStringLiteral("Spider"); }

private:
    QDevice* m_device;
    QAgent* m_os;
    QAgent* m_browser;
    QString m_agentString;
};
Q_DECLARE_METATYPE(QUserAgent)

Q_ENUMS(DeviceType);

class QUserAgentParser : public QObject {
    Q_OBJECT

public:
    explicit QUserAgentParser(const QString &regexesFilePath);
    Q_INVOKABLE QUserAgent* parse(const QString &userAgent) const noexcept;
    Q_INVOKABLE QDevice* parseDevice(const QString &userAgent) const noexcept;
    Q_INVOKABLE QAgent* parseOs(const QString &userAgent) const noexcept;
    Q_INVOKABLE QAgent* parseBrowser(const QString &userAgent) const noexcept;
    Q_INVOKABLE DeviceType deviceType(const QString &userAgent) const noexcept;

private:
    UserAgentParser m_parser;
};
