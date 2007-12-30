// WinDinkeditView.h : interface of the CWinDinkeditView class
//
/////////////////////////////////////////////////////////////////////////////

#ifndef WINDINKEDITVIEW_H
#define WINDINKEDITVIEW_H

class Sprite;
class CWinDinkeditDoc;

class CWinDinkeditView : public CListView
{
public:
	void displaySpriteMenu(Sprite* sprite, int screen_num, int sprite_num, int x, int y);
	void displayScreenMenu(int screen, int x, int y);
	void gainFocus();

protected: // create from serialization only
	CWinDinkeditView();
	DECLARE_DYNAMIC_CLASS(CWinDinkeditView)

// Attributes
public:
	CWinDinkeditDoc* GetDocument();
	int windowMoved(int x, int y);

// Operations
public:
	void OnAutoUpdateMinimap(CCmdUI* pCmdUI);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWinDinkeditView)
	public:
	virtual /*BOOL*/int PreCreateWindow(CREATESTRUCT& cs);
	virtual /*BOOL*/int OnScroll(unsigned int nScrollCode, unsigned int nPos, /*BOOL*/int bDoScroll = /*TRUE*/1);
	protected:
	virtual void OnInitialUpdate(); // called first time after construct
	virtual /*BOOL*/int OnScrollBy(wxSize sizeScroll, /*BOOL*/int bDoScroll = /*TRUE*/1);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWinDinkeditView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
public:
	//{{AFX_MSG(CWinDinkeditView)
	void OnLButtonDown(unsigned int nFlags, wxPoint point);
	void OnKeyDown(unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags);
	void OnSize(unsigned int nType, int cx, int cy);
	void OnMouseMove(unsigned int nFlags, wxPoint point);
	void OnKeyUp(unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags);
	void OnLButtonUp(unsigned int nFlags, wxPoint point);
	void OnMove(int x, int y);
	void OnLButtonDblClk(unsigned int nFlags, wxPoint point);
	void OnScreenProperties();
	void OnDeleteScreen();
	void OnSpriteProperties();
	void OnVision();
	void OnNewScreen();
	void OnRButtonDown(unsigned int nFlags, wxPoint point);
	void OnViewMinimap();
	void OnViewSpriteMode();
	void OnViewTileMode();
	void OnViewTileset1();
	void OnViewTileset10();
	void OnViewTileset11();
	void OnViewTileset3();
	void OnViewTileset4();
	void OnViewTileset5();
	void OnViewTileset6();
	void OnViewTileset7();
	void OnViewTileset8();
	void OnViewTileset9();
	void OnViewTileset2();
	void OnScreenMatch();
	void OnPaint();
	void OnSpriteHardness();
	void OnViewHardboxMode();
	void OnSetWarpBegin();
	void OnSetWarpEnd();
	void OnImportScreen();
	void OnAutoUpdateMinimap();
	void OnScreenShot();
	void OnStoreSprite();
	void OnFfcreate();
	void OnCopyScreen();
	void OnPasteScreen();
	void OnCompressScripts();
	void OnOptions();
	void OnEditUndo();
	void OnEditRedo();
	void OnRevertHardTile();
	void OnTransformHardnessNormal();
	void OnTransformHardnessLow();
	void OnTransformHardnessUnknown();
	void OnSetDefaultHardTile();
	void OnEditHardTile();
	//}}AFX_MSG
	void OnStyleChanged(int nStyleType, LPSTYLESTRUCT lpStyleStruct);
	DECLARE_EVENT_TABLE()
};

#ifndef _DEBUG  // debug version in WinDinkeditView.cpp
inline CWinDinkeditDoc* CWinDinkeditView::GetDocument()
   { return (CWinDinkeditDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif
