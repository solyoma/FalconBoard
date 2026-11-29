#pragma once
#ifndef _FALCONBOARD_H
#define _FALCONBOARD_H

#include <thread>	// for sleep when waiting for data through the pipe 'FalconBoardPipe'

#include <QtWidgets/QMainWindow>
#include <QApplication>
#include <QColorDialog>
#include <QFileDialog>
#include <QImageWriter>
#include <QInputDialog>
#include <QMenuBar>
#include <QMessageBox>
#include <QSpinBox>
#include <QCloseEvent>
#include <QEvent>
#include <QActionGroup>
#include <QScrollBar>

// to check if the application alread run we need these:
#include <QThread>
#include <QFileInfo>
#include <QtNetwork/QLocalServer>
#include <QtNetwork/QLocalSocket>
// link under windows with AdvAPI32.Lib and add network to Qt libraries


#ifndef _VIEWER
	#include "snipper.h"
	#include "pencolorsdialog.h"
#endif
#include "ui_FalconBoard.h"

//class DrawArea;

constexpr const char* TO_FRONT = "*toFront";
constexpr const int   TO_FRONT_SIZE = 8;

extern const QString appName ;
extern const QString keyName ;
extern const QString pipeName;
extern const QString fileExtension;


// ************************ helper **********************
QStringList GetTranslations();	// list of translation files
// ************************ /helper **********************

	class Listener;		// pre-declaration
#ifndef _VIEWER
	class Snapshotter;
#endif
// ************************ FalconBoard **********************
class FalconBoard : public QMainWindow
{
	Q_OBJECT

		//friend class ListenerThread;
#ifndef _VIEWER
		friend class Snapshotter;
#endif

public:
	FalconBoard(QSize screenSize, QWidget *parent = Q_NULLPTR);

	void StartListenerThread(QObject*parent=nullptr);

	void SetLanguages(QStringList &names, int act)
	{
		_actLanguage = act;
		_translations = names;
		_PopulateLanguageMenu();
	}

	static QSize screenSize;
protected:
	void closeEvent(QCloseEvent* event) override;
	void showEvent(QShowEvent* event) override;
	void focusInEvent(QFocusEvent* event) override;

	void dragEnterEvent(QDragEnterEvent* event);
	void dropEvent(QDropEvent* event);

public slots:
	void SlotToSetGrid(bool on, bool fixed, uint16_t value);
	void slotGridSpacingChanged(int val);
	void slotGridSpacingEditingFinished();
	void SlotDisplaySnapshotterRunning(bool on);
#ifndef _VIEWER
	void SlotGetArrowFlags(ArrowFlags& out);
	void SlotGetActAlpha(int& alpha);	// 0.. 100
#endif 

private slots:
	void on_actionLeftMargin_triggered();
	void on_actionShowGrid_triggered();
	void on_actionFixedGrid_triggered();
	void on_actionGridSize_triggered();

	void on_actionShowPageGuides_triggered();

	void on_actionAutocorrectTolerance_triggered();

	void on_actionLoad_triggered();
	void on_action_Close_triggered();
	void on_action_CloseAll_triggered();

	void on_actionGoToPage_triggered();
	void on_actionCleaRecentList_triggered();
	void _sa_actionRecentFile_triggered(int which);
	void _sa_actionLanguage_triggered(int which);

#ifndef _VIEWER
	void on_actionNew_triggered();
	void on_actionAppend_triggered();

	void on_actionSave_triggered();
	void on_actionSaveAs_triggered();

	void on_actionImportImage_triggered();

	void on_actionLoadBackground_triggered();
	void on_actionSaveVisible_triggered();
	void SaveVisibleAsTriggered();

	void on_actionUndo_triggered();
	void on_actionRedo_triggered();

	void on_actionPenBlackOrWhite_triggered() ;
	void on_actionPenT2_triggered();
	void on_actionPenT3_triggered();
	void on_actionPenT4_triggered();
	void on_actionPenT5_triggered();
	void on_actionPenT6_triggered();
	void on_actionPenT7_triggered();
	void on_actionEraser_triggered();

	void on_actionRotate_triggered();
	void on_actionRepeatRotation_triggered();
	void on_actionRotateLeft_triggered();
	void on_actionRotateRight_triggered();
	void on_actionRotate180_triggered();
	void on_actionHFlip_triggered();
	void on_actionVFlip_triggered();
	void on_actionRectangle_triggered();
	void on_actionDrawFilledRectangle_triggered();
	void on_actionDrawEllipse_triggered();
	void on_actionDrawFilledEllipse_triggered();

	void on_actionMarkCenterPoint_triggered();
	void on_actionXToCenterPoint_triggered();

	void on_action_Screenshot_triggered();
	void on_actionScreenshotTransparency_triggered();

	void on_actionClearRoll_triggered();
	void on_actionClearThisScreen_triggered();
	void on_actionClearDownward_triggered();

	void on_actionClearBackgroundImage_triggered();

	void on_actionLimitPaperWidth_triggered();
	void on_actionPrintLeftColumnOnly_triggered();

	void on_actionDefinePenColors_triggered();

	void on_action_InsertVertSpace_triggered();

	void on_actionApplyTransparencyToLoaded_triggered();

	void SlotForRubberBandSelection(int on);

	void SlotPenWidthChanged(int val);
	void SlotPenWidthEditingFinished();
	void SlotPenAlphaChanged(int val);
	void SlotPenAlphaEditingFinished();
	void SlotSetPenAlphaFromDrawArea(int value);

	void SlotForUndo(bool b);
	void SlotForRedo(bool b);
	void SlotForFocus();
	void SlotForPointerType(QTabletEvent::PointerType pt);

	void SlotForScreenshotReady(QRect geometry);
	void SlotForScreenShotCancelled();

	void SlotIncreaseBrushSize(int ds);
	void SlotDecreaseBrushSize(int ds);

	void SlotForDisplayCoordinates(QString text);
	void SlotForPenKindChange(FalconPenKind pk);
#endif
	void SlotForPenColorChanged();	// sent when 'history' is changed and pens are changed too changed actions when needed
	void SlotForChkGridOn(bool checked);
#ifndef _VIEWER
	void SlotForSnapshotTimer();
	void SlotSnapshotSaverFinished();
	void SlotTakeScreenshot(bool hideThisWindow);

	void SlotToggleArrowheadEnabled(bool b);
	void SlotLineStyleTextActivated (const QString& text);
	void SlotEndArrowTextActivated (const QString& text);
	void SlotStartArrowTextActivated(const QString& text);

#endif
	void on_actionPageSetup_triggered();
	void on_actionPrint_triggered() 
	{ 
#ifndef _VIEWER
		_QDoSaveModified(tr("print"));
#endif

		_drawArea->Print();  
	}
	void on_actionExportToPdf_triggered();

	void on_actionAllowMultipleProgramInstances_triggered();

	void on_actionAbout_triggered();
	void on_actionHelp_triggered();

	void on_actionSystemMode_triggered();
	void on_actionLightMode_triggered();
	void on_actionWhiteMode_triggered();
	void on_actionDarkMode_triggered();
	void on_actionBlackMode_triggered();

	void SlotForAddNewTab(QString name);
	void SlotForTabChanged(int index);
	void SlotForTabCloseRequested(int index);
	void SlotForTabMoved(int from, int to);
	void SlotForTabSwitched(int direction); //1: right, 2: left - no tab history

	void SlotDocLengthChanged(int pageHeight, int topleft, int maxY); // enables vertical scrollbar if maxY > page height
	void SlotScrollPosChanged(int newPos);

	void SlotForActivate();

#ifndef _VIEWER
   signals:
	void SignalDrawPenColorBy(int key);
	void SignalPenColorChanged(const DrawColors &drwclr);
	void SignalToSaveSnapshots(IntVector& which);
	void SignalSnapshotInterrupted();

#endif
   signals:
	void SignalGridSpacingChanged(int spacing);
	void SignalToCloseServer();

private:
	Ui::FalconBoardClass ui;

	COUNTER _busy;
	bool _firstShown = false;	// main window was shown first

	QThread _listenerThread
#ifndef _VIEWER
		, _snapshotterThread
#endif
		;
	bool _listenNoMore = false;	// set when the listener thread is to be closed
#ifndef _VIEWER
	QTimer _snapshotTimer;
#endif

	Listener* _pListener = nullptr;
#ifndef _VIEWER
	Snapshotter* _pSnapshotter = nullptr;
#endif

	QStringList _translations;	// list of *.qm files in resources
	int _actLanguage = -1;			// index in list of languages ordered by abbreviations 
	QSignalMapper _languageMapper;

	bool	_eraserOn = false;

		// default icons
	QIcon	_iconPen;	// set from white and change colors as required
	QIcon   _iconExit		   ;
	QIcon   _iconEraser		   ;
	QIcon   _iconNew		   ;
	QIcon   _iconOpen		   ;
	QIcon   _iconPrint		   ;
	QIcon   _iconSave		   ;
	QIcon   _iconSaveAs		   ;
	QIcon   _iconUndo		   ;
	QIcon   _iconRedo		   ;
	QIcon   _iconScreenShot	   ;
	QIcon	_iconLeftArrStart  ;
	QIcon	_iconRightArrStart ;
	QIcon	_iconLeftArrEnd    ;
	QIcon	_iconRightArrEnd   ;

	QString _backgroundImageName;	// get format from extension
	QString _sImageName;			// background image
	QByteArray _fileFormat = "png";

	QScrollBar* _pScrollBar = nullptr;	// scroll bar for the draw area
	DrawArea * _drawArea;
	QSpinBox * _psbPenWidth = nullptr;	// put on toolbar
	QSpinBox * _psbPenAlpha = nullptr;	// put on toolbar
#ifndef _VIEWER
	QCheckBox* _psbUseLineArrow = nullptr;
				// these 3 are icon based:
	QComboBox* _psbLineStyleCombo = nullptr;
	QComboBox* _psbEndArrowCombo = nullptr;
	QComboBox* _psbStartArrowCombo = nullptr;
#endif
	QSpinBox * _psbGridSpacing = nullptr;	// - " -
	QCheckBox* _pChkGridOn = nullptr;
	QTabBar  * _pTabs = nullptr;
	QLabel   * _plblCoordinates = nullptr;		// put on status bar
	QLabel   * _plblMsg = nullptr;				// put on status bar after _plblCoordinates

	int		_nLastTab=-1;	// needed for tab change in slot as QTabBar send switch after already switched
	int _dontCareForTabChange = false; //true: no history switch and invalidate current history

	QList<QAction*> _saveAsActs;

	// recent files 
	QSignalMapper _signalMapper;
	QStringList _recentList;


	QActionGroup* _penGroup; //,		// these are needed for radiobutton like behaviour for actions in the group 
				//*_modeGroup;

#ifndef _VIEWER
	QPointer<Snipper> _pSnipper = nullptr;		// screen grab label
#endif

	QString _sBackgroundColor,			// depends of the mood
		_sBackgroundHighlightColor,
		_sDisabledColor,
		_sEditBackgroundColor,
		_sEditTextColor,
		_sGridColor,
		_sMarginColor,
		_sPageGuideColor,
		_sPressedBackground,
		_sSelectedBackgroundColor,
		_sTextColor,
		_sToolBarColor,
		_sTabBarActiveTextColor,
		_sTabBarInactiveTextColor,
		_sToolTipTextColor,
		_sToolTipBackground,
		_sUnselectedBackgroundColor
		;

	bool _useScreenshotTransparency = false;
	qreal _transparencyFuzzyness = 0.0;
	QColor _screenshotTransparencyColor;

	ScreenMode _screenMode = ScreenMode::smSystem;

	QString _lastDir, _lastPDFDir, _lastSaveName;
	int _nGridSpacing = 64;

	void RestoreState();
	void SaveState();
	void SaveTabState();	// for all tabs after each timed snapshot save
	void SaveTabState(IntVector &tabindex);	// for tabs in list

#ifdef _VIEWER
	void _RemoveMenus();
#endif
	QIcon _ColoredIcon(const QIcon& sourceIcon, QColor colorW, QColor colorB = QColor());
	void _LoadIcons();
	void _SetupIconsForPenColors(DrawColors *fromColors = nullptr);		// depend on mode

	void _LoadFiles(QStringList fileNames);
	void _SaveLastDirectory(QString fileName);
	bool IsAnEmptyTab() const
	{
		bool bOverwritable = pHistory->Name().isEmpty() &&
			!pHistory->IsModified() && !pHistory->LastSavedAsSnapshot();
		return bOverwritable;
	}
	bool _LoadData(int index = -1);	// into the index-th history (-1: current)
	void _AddToRecentList(QString path);

	void _CreateAndAddActions();
	void _UncheckOtherModes(ScreenMode mode);

#ifndef _VIEWER

	void _QDoSaveModified(const QString s)
	{
		if (pHistory->IsModified())
		{
			QString cs = tr("Do you want to save the document before %1?\n\n(You may set automatic save in the Options menu.)").arg(s);
			if (ui.actionAutoSaveBeforePrintOrExport->isChecked() ||
				(QMessageBox::question(this, tr("FalconBoard - Question"), cs) == QMessageBox::Yes))
			{
				_drawArea->Save(-1);
				_SetResetChangedMark(-1);
			}
		}

	}
	QString _NextUntitledName();
	void _AddSaveVisibleAsMenu();
	void _DoScreenshot(bool hide);	// if hide is true this window will be hidden before screenshot taken

	SaveResult _saveResult = srSaveSuccess;	// because save as slot can't return a value
	int _saveCount = 0;						// this many documents saved
#endif
	void _SaveTabStates(QSettings*& s, IntVector& tabs);
#ifndef _VIEWER
			// for _SaveXX() 0: cancelled, -1 error, 1 success
	bool _StopSnapshotTimerAndWaitForIt();	// returns true if timer was running, false otherwise
	SaveResult _SaveConditionally(int index, bool mustAsk = false, bool onClose = false);
	SaveResult _SaveFile(const QString name);
	void _StartSnapshotSaveThread();
	bool _SaveBackgroundImage();
	void _SetPenCommon(FalconPenKind pk);
	void _SelectPen();	// for _actPenIndex
	void _SetPenWidthSpinValue();
	void _SetPenAlphaSpinValue();
	void _SetCursor(DrawCursorShape cs);
	void _SelectTransparentPixelColor();
	void _ConnectScreenshotLabel();
	void _DisconnectScreenshotLabel();
#endif
	QString _FileNameToTabText(QString fname);

	void __MakeIconCommon(QPainter& painter, Qt::PenStyle style);
	int  _AddNewTab(QString fname = QString(), bool loadIt = true, bool force=false);
	int  _AddNewTabForSnapshot(QString fname, bool loadIt = true, bool force=false);
	void _CloseTab(int index);
	QIcon _MakeLineIcon(Qt::PenStyle style);
	QIcon _MakeArrowIcon(ArrowType type);
	void _SetResetChangedMark(int index);
	void _SetTabText(int index, QString fname);
	void _PrepareActionIcons();
	void _SetupMode(ScreenMode mode);
	void _ClearRecentMenu();
	void _PopulateRecentMenu();		// from recentList
	void _PopulateLanguageMenu();	// from _translations (no clear)
	void _SetWindowTitle(QString qs);
};
// ========================================================= Listener ==========================================

class Listener	: public QObject
{
	Q_OBJECT
public:
	explicit Listener(FalconBoard& falconBoard)
				: _falconBoard(falconBoard)
	{
		_pLocalServer  = new QLocalServer(nullptr); // original parent in different thread
		_pLocalServer->listen(pipeName);
		connect(_pLocalServer, &QLocalServer::newConnection, this, &Listener::SlotForConnection);
	}

public slots:
	void SlotForCloseSocket()
	{
		if (_pLocalServer)
		{
			_pLocalServer->close();
			delete _pLocalServer;
			_pLocalServer = nullptr;
		}
	}
	void SlotForConnection()
	{
		GetDataFromServer();
	}

signals:
	void SignalAddNewTab(QString);
	void SignalActivate();

private:
	QLocalServer* _pLocalServer;
	FalconBoard& _falconBoard;

	void GetDataFromServer()	// called when a connection is detected
	{
		if (_pLocalServer->waitForNewConnection(100))
		{
			QLocalSocket* clientSocket = _pLocalServer->nextPendingConnection();
			// DEBUG
#ifdef _DEBUG
			qDebug("Listener Thread: connection detected for pipe '%s'", _pLocalServer->serverName().toStdString().c_str());
#endif
			if (clientSocket)
			{
				// DEBUG
#ifdef _DEBUG
				qDebug("               : clientSocket created");
#endif
				QByteArray data = clientSocket->readAll();
				// DEBUG
#ifdef _DEBUG
				qDebug("Listener Thread: raw data size: %d", data.size());
#endif
				if (!data.isEmpty())
				{
					// Split on the null separator and take the first non-empty chunk.
					// This removes trailing/embedded NULs from the part we decode.
					QList<QByteArray> parts = data.split('\0');
					QByteArray part;
					for (const QByteArray& p : parts)
					{
						if (!p.isEmpty())
						{
							part = p;
							break;
						}
					}
					// If everything was empty (rare), fall back to the whole buffer trimmed of trailing NULs
					if (part.isEmpty())
					{
						int realSize = data.size();
						while (realSize > 0 && data[realSize - 1] == '\0') --realSize;
						part = data.left(realSize);
					}

#ifdef _DEBUG
					qDebug("Listener Thread: first part size: %d, bytes: '%s'", part.size(), part.constData());
#endif
					// If the part equals the TO_FRONT command (ASCII) skip loading and only activate.
					if (part != QByteArray(TO_FRONT))
					{
						// Interpret as UTF-8 to reconstruct non-ASCII file paths.
						QString received = QString::fromUtf8(part);
						emit SignalAddNewTab(received);
					}
					clientSocket->flush();
				}

				emit SignalActivate();
			}
		}
	}
};
// ========================================================= Snapshotter ==========================================
#ifndef _VIEWER
class Snapshotter : public QObject
{
	Q_OBJECT
public:
	explicit Snapshotter(FalconBoard* falconBoard, IntVector &whose) : _falconBoard(falconBoard), _whose(whose), QObject(nullptr)
	{

	}
public slots:
	void SlotToSaveSnapshots();
	void SlotToInterruptSnapshotSave();
signals:
	void SignalFinished();
	void SignalToStopHistorySave();
	void SignalSnapshotterRunning(bool);
private:
	FalconBoard* _falconBoard; 
	IntVector _whose;
	bool _interrupted = false;
};
#endif		// _not VIEWER

#endif

