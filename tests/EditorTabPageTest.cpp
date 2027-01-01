#include "EditorTabPageTest.h"

#include <QTest>

#include "CodeViewer.h"
#include "Config.h"
#include "EditorTabPage.h"
#include "File.h"
#include "SpellChecker.h"

void EditorTabPageTest::undoChangeEmitsCompleteSnapshot()
{
    Config config;
    SpellChecker spellChecker;
    EditorTabPage page(
        File(Common::Source::LOCAL, QStringLiteral("test.txt"), QString()),
        config, spellChecker, nullptr);

    EditorActionsAvailability latestAvailability;
    connect(&page, &EditorTabPage::actionsAvailabilityChanged, &page,
            [&latestAvailability](EditorActionsAvailability actionsAvailability)
            { latestAvailability = actionsAvailability; });

    auto* codeViewer{page.findChild<CodeViewer*>()};
    QVERIFY(codeViewer != nullptr);

    codeViewer->insertPlainText(QStringLiteral("text"));
    QVERIFY(page.actionsAvailability().canUndo_);
    QVERIFY(!page.actionsAvailability().canRedo_);
    QVERIFY(latestAvailability.canUndo_);
    QVERIFY(!latestAvailability.canRedo_);
    QVERIFY(!latestAvailability.hasSelection_);
}

void EditorTabPageTest::selectionChangeEmitsCompleteSnapshot()
{
    Config config;
    SpellChecker spellChecker;
    EditorTabPage page(
        File(Common::Source::LOCAL, QStringLiteral("test.txt"), QString()),
        config, spellChecker, nullptr);

    auto* codeViewer{page.findChild<CodeViewer*>()};
    QVERIFY(codeViewer != nullptr);
    codeViewer->insertPlainText(QStringLiteral("text"));

    EditorActionsAvailability latestAvailability;
    connect(&page, &EditorTabPage::actionsAvailabilityChanged, &page,
            [&latestAvailability](EditorActionsAvailability actionsAvailability)
            { latestAvailability = actionsAvailability; });

    codeViewer->selectAll();
    QVERIFY(page.actionsAvailability().hasSelection_);
    QVERIFY(latestAvailability.hasSelection_);
    QVERIFY(latestAvailability.canUndo_);
    QVERIFY(!latestAvailability.canRedo_);
}

void EditorTabPageTest::redoChangeEmitsCompleteSnapshot()
{
    Config config;
    SpellChecker spellChecker;
    EditorTabPage page(
        File(Common::Source::LOCAL, QStringLiteral("test.txt"), QString()),
        config, spellChecker, nullptr);

    auto* codeViewer{page.findChild<CodeViewer*>()};
    QVERIFY(codeViewer != nullptr);
    codeViewer->insertPlainText(QStringLiteral("text"));

    EditorActionsAvailability latestAvailability;
    connect(&page, &EditorTabPage::actionsAvailabilityChanged, &page,
            [&latestAvailability](EditorActionsAvailability actionsAvailability)
            { latestAvailability = actionsAvailability; });

    codeViewer->undo();
    QVERIFY(!page.actionsAvailability().canUndo_);
    QVERIFY(page.actionsAvailability().canRedo_);
    QVERIFY(!latestAvailability.canUndo_);
    QVERIFY(latestAvailability.canRedo_);
    QVERIFY(!latestAvailability.hasSelection_);
}
