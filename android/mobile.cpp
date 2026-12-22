#include <QApplication>
#include <QContextMenuEvent>
#include <QDir>
#include <QDirIterator>
#include <QGestureEvent>
#include <QGraphicsView>
#include <QMouseEvent>
#include <QScrollBar>
#include <QStandardPaths>

#include "mobile.h"

void installBundledData()
{
#ifdef Q_OS_ANDROID
    const QString source = "assets:/data";
    const QString target = QStandardPaths::writableLocation( QStandardPaths::AppDataLocation )+"/data";
    const QString marker = target+"/.installed-" APP_VERSION;
    if( QFile::exists( marker ) ) return;

    bool ok = true;
    QDirIterator it( source, QDir::Files, QDirIterator::Subdirectories );
    while( it.hasNext() )
    {
        const QString from = it.next();
        const QString to   = target+from.mid( source.length() );
        QDir().mkpath( QFileInfo( to ).absolutePath() );
        QFile::remove( to );
        if( QFile::copy( from, to ) ) QFile::setPermissions( to, QFile::ReadOwner|QFile::WriteOwner );
        else ok = false;
    }
    QFile file( marker );
    if( ok ) file.open( QIODevice::WriteOnly );
#endif
}

TouchControls::TouchControls( QGraphicsView* view )
             : QObject( view )
             , m_view( view )
{
    view->viewport()->grabGesture( Qt::PinchGesture );
    view->viewport()->grabGesture( Qt::TapAndHoldGesture );
    view->viewport()->installEventFilter( this );
}

bool TouchControls::eventFilter( QObject* obj, QEvent* event )
{
    if( event->type() != QEvent::Gesture ) return QObject::eventFilter( obj, event );

    QGestureEvent* gestures = static_cast<QGestureEvent*>( event );
    QWidget* viewport = m_view->viewport();

    if( QGesture* g = gestures->gesture( Qt::PinchGesture ) )
    {
        QPinchGesture* pinch = static_cast<QPinchGesture*>( g );
        if( pinch->state() == Qt::GestureStarted ) // End the drag started by the first finger
        {
            QPoint pos = viewport->mapFromGlobal( pinch->hotSpot().toPoint() );
            QMouseEvent release( QEvent::MouseButtonRelease, pos, Qt::LeftButton, Qt::NoButton, Qt::NoModifier );
            QApplication::sendEvent( viewport, &release );
        }
        qreal factor = pinch->scaleFactor();
        m_view->scale( factor, factor );

        QPointF delta = pinch->centerPoint() - pinch->lastCenterPoint();
        if( pinch->state() == Qt::GestureUpdated )
        {
            QScrollBar* h = m_view->horizontalScrollBar();
            QScrollBar* v = m_view->verticalScrollBar();
            h->setValue( h->value() - qRound( delta.x() ) );
            v->setValue( v->value() - qRound( delta.y() ) );
        }
        return true;
    }
    if( QGesture* g = gestures->gesture( Qt::TapAndHoldGesture ) )
    {
        if( g->state() == Qt::GestureFinished )
        {
            QTapAndHoldGesture* hold = static_cast<QTapAndHoldGesture*>( g );
            QPoint global = hold->position().toPoint();
            QContextMenuEvent menu( QContextMenuEvent::Mouse, viewport->mapFromGlobal( global ), global );
            QApplication::sendEvent( viewport, &menu );
        }
        return true;
    }
    return QObject::eventFilter( obj, event );
}
