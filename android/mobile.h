#pragma once
#include <QObject>

class QGraphicsView;

// Copy data shipped inside the APK to writable storage (once per version)
void installBundledData();

// Two fingers: zoom and pan. Long press: context menu (right click)
class TouchControls : public QObject
{
    public:
        explicit TouchControls( QGraphicsView* view );
        bool eventFilter( QObject* obj, QEvent* event ) override;
    private:
        QGraphicsView* m_view;
};
