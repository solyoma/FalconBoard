#pragma once
// common event handling for mouse and tablet(pen)

// others included in DrawArea
#include <QEvent>
class MyPointerEvent : public QEvent
{
	class MyMouseEvent :public QMouseEvent	// wrapper for Qt5
	{
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	public:
		QPointF globalPosition() const
		{
			return QPointF(globalPos() );
		} 
#endif
	};
	class MyTabletEvent :public QTabletEvent	// wrapper for Qt5
	{
	public:
		typedef QTabletEvent::PointerType PointerType;
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
		enum MyPointerType { 
			UnknownPointer = QTabletEvent::UnknownPointer, 
			Pen=QTabletEvent::Pen, 
			Cursor = QTabletEvent::Cursor, Eraser = QTabletEvent::Eraser };

		QPointF globalPosition() const
		{
			return QPointF(globalPos() );
		} 
#else
		enum MyPointerType { 
			UnknownPointer = QPointingDevice::Unknown, 
			Pen = QPointingDevice::Pen, 
			Cursor = QPointingDevice::Cursor, 
			Eraser = QPointingDevice::Eraser };

		PointerType pointerType() const
		{
			return QTabletEvent::pointerType();
		}
#endif
	};
public:
	QEvent* pevent;
	bool fromPen = false;
	Qt::MouseButton button = Qt::NoButton;
	Qt::MouseButtons buttons;
	Qt::KeyboardModifiers mods;
	QPoint pos;
	QPoint globalPos;
	qreal pressure = 1.0;	// always maximum for mouse
	MyTabletEvent::PointerType pointerT = MyTabletEvent::PointerType::UnknownPointer;

	MyPointerEvent(bool fromPen, QEvent* pevent) : QEvent(pevent->type()), pevent(pevent), fromPen(fromPen)
	{
		MyMouseEvent* pme;
		QWheelEvent* pwe;
		QTabletEvent* ptble;

		if (fromPen)
		{
			ptble = static_cast<QTabletEvent*>(pevent);
			pos = ptble->pos();
			globalPos = ptble->globalPos();
			button = ptble->button();
			buttons = ptble->buttons();
			mods = ptble->modifiers();
			pressure = ptble->pressure();
			pointerT = ptble->pointerType();
		}
		else
		{
			if (pevent->type() == QEvent::Wheel)
			{
				pwe = static_cast<QWheelEvent*>(pevent);
				buttons = pwe->buttons();
				pos = pwe->position().toPoint();
				globalPos = pwe->globalPosition().toPoint();

			}
			else
			{
				pme = static_cast<MyMouseEvent*>(pevent);
				pos = pme->pos();

				globalPos = pme->globalPosition().toPoint();
				button = pme->button();
				buttons = pme->buttons();
				mods = pme->modifiers();
			}
		}
	}
};
