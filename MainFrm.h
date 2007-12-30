// MainFrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////

#ifndef MAINFRM_H
#define MAINFRM_H

#include <wx/splitter.h>

#include "StatusBar.h"

class CWinDinkeditView;
class CLeftView;

class CMainFrame : public wxFrame
{

public:
	int updateMousePos(int screen, int x, int y);
	int updateVision(int vision);
	int updateScreenMatch(bool enabled);
	int updateSpriteHard(bool enabled);
	int setStatusText(char *text);
	
protected: // create from serialization only
	CMainFrame();
	DECLARE_CLASS(CMainFrame)

// Attributes
protected:
	wxSplitterWindow m_wndSplitter;
public:

// Operations
public:
	void OnUpdateMousePos(CCmdUI* pCmdUI);
	void OnUpdateVision(CCmdUI* pCmdUI);
	void OnUpdateScreenMatch(CCmdUI* pCmdUI);
	void OnUpdateSpriteHard(CCmdUI* pCmdUI);
	void OnTimer(unsigned int nIdEvent);
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual /*BOOL*/int OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual /*BOOL*/int PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL


	void OnAppAbout();
	void OnNewDmod();


// Implementation
public:
	virtual ~CMainFrame();
	CWinDinkeditView* GetRightPane();
	CLeftView* GetLeftPane();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

public:  // control bar embedded members
	CProgStatusBar  m_wndStatusBar;
	wxToolBar    m_wndToolBar;
	CReBar      m_wndReBar;
	wxGauge m_wndProgress;
	wxDialogBar      m_wndDlgBar;

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	int OnCreate(LPCREATESTRUCT lpCreateStruct);
	void OnMove(int x, int y);
	void OnUpdateDmodProperties(CCmdUI* pCmdUI);
	void OnUpdateFileSave(CCmdUI* pCmdUI);
	//}}AFX_MSG
	void OnUpdateViewStyles(CCmdUI* pCmdUI);
	void OnViewStyle(unsigned int nCommandID);
	DECLARE_EVENT_TABLE()
public:
	void OnFileSave();
	void OnFilePlaygame();
	void OnUpdateFilePlaygame(CCmdUI *pCmdUI);
};

/////////////////////////////////////////////////////////////////////////////

extern CMainFrame* mainWnd;

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif
