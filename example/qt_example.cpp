#include <QCoreApplication>
#include <QString>
#include <QVariant>
#include <QStringList>

#include "spdlog_qformat.h"  // IWYU pragma: keep

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);

    // Test QString with spdlog
    QString qstr = "Hello from QString!";
    spdlog::info("QString test: {}", qstr);

    // Test QString with Chinese characters
    QString qstr_cn = QString::fromUtf8("你好，世界！");
    spdlog::info("QString with Chinese: {}", qstr_cn);

    // Test QVariant with different types
    QVariant intVar = 42;
    QVariant doubleVar = 3.14159;
    QVariant stringVar = QString("QVariant string");
    QVariant boolVar = true;

    spdlog::info("QVariant int: {}", intVar);
    spdlog::info("QVariant double: {}", doubleVar);
    spdlog::info("QVariant string: {}", stringVar);
    spdlog::info("QVariant bool: {}", boolVar);

    // Test multiple QString in one log
    QString name = "spdlog";
    QString version = "1.16.0";
    spdlog::info("Welcome to {} version {}", name, version);

    // Test with different log levels
    QString warnMsg = "This is a warning message";
    QString errorMsg = "This is an error message";
    spdlog::warn("Warning: {}", warnMsg);
    spdlog::error("Error: {}", errorMsg);

    // Test with formatted QString
    QString formattedStr = QString("Value: %1, Name: %2").arg(100).arg("test");
    spdlog::info("Formatted QString: {}", formattedStr);

    spdlog::info("Qt QString support example completed!");

    return 0;
}
