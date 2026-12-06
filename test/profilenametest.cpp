#include <gtest/gtest.h>

#include "toolbox.h"

TEST(profileNameTest, AcceptsOrdinaryNames)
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
        EXPECT_TRUE(isValidProfileName(name)) << "rejected: " << name.toStdString();
}

TEST(profileNameTest, RejectsPathTraversalAndDelimiters)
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
        EXPECT_FALSE(isValidProfileName(name)) << "accepted: " << name.toStdString();
}
