#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
// ScriptCompressor.cpp : implementation file
//


#include "WinDinkedit.h"
#include "ScriptCompressor.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// ScriptCompressor dialog


ScriptCompressor::ScriptCompressor(wxWindow* pParent /*=NULL*/)
	: wxDialog(ScriptCompressor::IDD, pParent)
{
	//{{AFX_DATA_INIT(ScriptCompressor)
	m_delete_c_files = /*FALSE*/0;
	m_remove_comments = /*FALSE*/0;
	//}}AFX_DATA_INIT
}


void ScriptCompressor::DoDataExchange(wxValidator* pDX)
{
	wxDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ScriptCompressor)
	DDX_Check(pDX, IDC_DELETE_C_FILES, m_delete_c_files);
	DDX_Check(pDX, IDC_REMOVE_COMMENTS, m_remove_comments);
	//}}AFX_DATA_MAP
}


BEGIN_EVENT_TABLE(ScriptCompressor, wxDialog)
	//{{AFX_MSG_MAP(ScriptCompressor)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_EVENT_TABLE()

/////////////////////////////////////////////////////////////////////////////
// ScriptCompressor message handlers
