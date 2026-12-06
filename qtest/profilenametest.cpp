#include <QTest>
#include <QStringList>

#include "toolbox.h"

class ProfileNameTest : public QObject
{
    Q_OBJECT
private slots:
    void acceptsOrdinaryNames();
    void rejectsPathTraversalAndDelimiters();
};

void ProfileNameTest::acceptsOrdinaryNames()
{
    const QStringList names = {
        "Default",
        "My Profile",
        "Мой профиль",
        "1.2 test",
        "a-b_c",
        "a..b",
        "-dash",
        "pro.file"
    };

    for (const QString &name : names)
        QVERIFY2(isValidProfileName(name), qPrintable("rejected: " + name));
}

void ProfileNameTest::rejectsPathTraversalAndDelimiters()
{
    const QStringList names = {
        "",
        " lead",
        "trail ",
        ".",
        "..",
        "...",
        "a/b",
        "../escape",
        "a\\b",
        "a=b",
        "a|b",
        "[section]",
        "a]b",
        "a\tb",
        "a\nb"
    };

    for (const QString &name : names)
        QVERIFY2(!isValidProfileName(name), qPrintable("accepted: " + name));
}

QTEST_APPLESS_MAIN(ProfileNameTest)
#include "profilenametest.moc"
