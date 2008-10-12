#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
// VisionChange.cpp : implementation file
//


#include "WinDinkedit.h"
#include "VisionChange.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// VisionChange dialog


VisionChange::VisionChange(wxWindow* pParent /*=NULL*/)
	: wxDialog(VisionChange::IDD, pParent)
{
	//{{AFX_DATA_INIT(VisionChange)
	m_vision = 0;
	//}}AFX_DATA_INIT
}


void VisionChange::DoDataExchange(wxValidator* pDX)
{
	wxDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(VisionChange)
	DDX_Text(pDX, IDC_Vision, m_vision);
	//}}AFX_DATA_MAP
}


BEGIN_EVENT_TABLE(VisionChange, wxDialog)
	//{{AFX_MSG_MAP(VisionChange)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_EVENT_TABLE()

/////////////////////////////////////////////////////////////////////////////
// VisionChange message handlers

