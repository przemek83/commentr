#ifndef EDITORTABPAGETEST_H
#define EDITORTABPAGETEST_H

#include <QObject>

class EditorTabPageTest : public QObject
{
    Q_OBJECT

private slots:
    static void undoChangeEmitsCompleteSnapshot();
    static void selectionChangeEmitsCompleteSnapshot();
    static void redoChangeEmitsCompleteSnapshot();
};

#endif  // EDITORTABPAGETEST_H
