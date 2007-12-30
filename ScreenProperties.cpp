#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
// ScreenProperties.cpp : implementation file
//


#include "WinDinkedit.h"
#include "ScreenProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// ScreenProperties dialog


ScreenProperties::ScreenProperties(wxWindow* pParent /*=NULL*/)
	: wxDialog(ScreenProperties::IDD, pParent)
{
	//{{AFX_DATA_INIT(ScreenProperties)
	m_inside = /*FALSE*/0;
	m_midi = 0;
	m_script = _T("");
	//}}AFX_DATA_INIT
}


void ScreenProperties::DoDataExchange(wxValidator* pDX)
{
	wxDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ScreenProperties)
	DDX_Check(pDX, IDC_Inside, m_inside);
	DDX_Text(pDX, IDC_Midi, m_midi);
	DDX_Text(pDX, IDC_Script, m_script);
	DDV_MaxChars(pDX, m_script, 20);
	//}}AFX_DATA_MAP
}


BEGIN_EVENT_TABLE(ScreenProperties, wxDialog)
	//{{AFX_MSG_MAP(ScreenProperties)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
	EVT_BUTTON(wxOK, OnBnClickedOk)
END_EVENT_TABLE()

/////////////////////////////////////////////////////////////////////////////
// ScreenProperties message handlers

void ScreenProperties::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	OnOK();
}
