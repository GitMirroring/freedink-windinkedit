// WinDinkedit.h : main header file for the WINDINKEDIT application
//

#ifndef WINDINKEDIT_H
#define WINDINKEDIT_H

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditApp:
// See WinDinkedit.cpp for the implementation of this class
//

class CWinDinkeditApp : public wxApp
{
public:
	CWinDinkeditApp();

// Overrides
	public:
	bool OnInit();
	int OnExit();

// Implementation
	protected:
	wxDocManager* m_docManager;

	DECLARE_EVENT_TABLE()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

DECLARE_APP(CWinDinkeditApp)
#endif
