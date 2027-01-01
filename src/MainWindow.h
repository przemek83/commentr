#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QFileInfo>
#include <QMainWindow>
#include <QModelIndex>

#include "Config.h"
#include "EditorTabPage.h"
#include "FileBrowser/FileAccessMode.h"
#include "SpellChecker.h"
#include "SyntaxLang.h"

namespace Ui
{
class MainWindow;
}  // namespace Ui

class QListView;
class QLabel;
class Highlighter;
class File;
class BrowseFilesWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Config config, SpellChecker spellChecker);
    ~MainWindow() override;

protected:
    void keyReleaseEvent(QKeyEvent* event) override;

    void resizeEvent(QResizeEvent* event) override;

private:
    Q_DISABLE_COPY_MOVE(MainWindow)

    void connectActions();

    void manageActions(bool tabExist);

    enum StackedPage : uint8_t
    {
        PAGE_MAIN = 0,
        PAGE_FILE_BROWSER,
    };

    void initMenus();

    void setupTabsAlignmentMenu(const Config& config);

    void setupToolbarActionsMenu(const Config& config);

    void setupLanguageActionsMenu();

    void setupRecentFiles(const Config& config);

    void setupStyles(const Config& config);

    void rebuildToolbar();

    void changeModeForCurrentTab(SyntaxLang mode) const;

    void setProperLangActionForMode(SyntaxLang mode);

    void updateEditorActionsAvailability(
        const EditorActionsAvailability& actionsAvailability);

    void setAvailableFunctionalities(bool visible);

    void changeTabPosition(QTabWidget::TabPosition position);

    void createAndShowBrowseFilesWidget(FileAccessMode mode);

    void changeSize(float factor);

    void changeToolbarPosition(Qt::ToolBarArea area);

    void setupChangeSizeActions();

    void setupToolbarPositionActions();

    void setupEditorModeActions() const;

    void resetStyle() const;

    std::unique_ptr<Ui::MainWindow> ui_;

    int newFileCounter_{0};

    Config config_;

    SpellChecker spellChecker_;

private slots:
    void saveFile();

    void search() const;

    void zoomIn() const;

    void zoomOut() const;

    void undo() const;

    void redo() const;

    void copy();

    void cut();

    void paste() const;

    void toolbarFileOperations(bool checked);

    void toolbarCutCopyPaste(bool checked);

    void toolbarZoomInOut(bool checked);

    void toolbarUndoRedo(bool checked);

    void toolbarSearch(bool checked);

    void checkSpellingInComments(bool checked);

    void lineWrap(bool checked);

    void exitApplication();

    void showToolbar(bool checked);

    void newFile();

    void showAbout();

    void showQtLicense();

    void showHidenKeyboard() const;

    void toolbarKeyboardActivated(bool checked);

    void closeCurrentTab();

    void qtStylePicked();

    void currentTabPageChanged(int index);

    void clipboardDataChanged();

    void showMainPage();

    void showStatusMsg(const QString& msg);

    void focusHasChanged(QWidget* old, QWidget* current);

    void createNewTab(File file);

    void saveFileFromTab(const File& file);

    void openRecentFile();

    void actionMenuTriggered();

signals:
    void windowResized();
};

#endif  // MAINWINDOW_H
