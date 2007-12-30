// LeftView.h : interface of the CLeftView class
//
/////////////////////////////////////////////////////////////////////////////

#ifndef AFX_LEFTVIEW_H
#define AFX_LEFTVIEW_H

class CWinDinkeditDoc;

class CLeftView : public CTreeView
{
protected: // create from serialization only
	CLeftView();
	DECLARE_DYNAMIC_CLASS(CLeftView)

// Attributes
public:
	CWinDinkeditDoc* GetDocument();
	int PopulateTree();
	void UpdateVisionTree();
	void UpdateSpriteLibraryTree();
	void UpdateScriptTree();

private:
	HTREEITEM visions_root;
	HTREEITEM script_root;
	HTREEITEM sprite_library_root;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLeftView)
	public:
	virtual void OnDraw(wxDC* pDC);  // overridden to draw this view
	virtual /*BOOL*/int PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual void OnInitialUpdate(); // called first time after construct
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLeftView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CLeftView)
	void OnLButtonDblClk(unsigned int nFlags, wxPoint point);
	void OnKeyDown(unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags);
	void OnKeyUp(unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags);
	void OnRefreshList();
	void OnRButtonDown(unsigned int nFlags, wxPoint point);
	void OnDeleteSpriteEntry();
	void OnRenameSpriteEntry();
	//}}AFX_MSG
	DECLARE_EVENT_TABLE()
};

#ifndef _DEBUG  // debug version in LeftView.cpp
inline CWinDinkeditDoc* CLeftView::GetDocument()
   { return (CWinDinkeditDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif
