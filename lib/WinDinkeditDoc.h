// WinDinkeditDoc.h : interface of the CWinDinkeditDoc class
//
/////////////////////////////////////////////////////////////////////////////

#ifndef WINDINKEDITDOC_H
#define WINDINKEDITDOC_H

#include <wx/docview.h>

class CWinDinkeditDoc : public wxDocument
{
protected: // create from serialization only
	CWinDinkeditDoc();
	DECLARE_DYNAMIC_CLASS(CWinDinkeditDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWinDinkeditDoc)
	public:
	virtual bool OnNewDocument();
	virtual /*BOOL*/int OnOpenDocument(char* lpszPathName);
	virtual bool OnCloseDocument();
	virtual /*BOOL*/int CanCloseFrame(wxFrame* pFrame);
	protected:
	virtual bool OnSaveModified();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWinDinkeditDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CWinDinkeditDoc)
	void OnDmodProperties();
	//}}AFX_MSG
	DECLARE_EVENT_TABLE()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif
