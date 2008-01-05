#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
// WinDinkeditDoc.cpp : implementation of the CWinDinkeditDoc class
//


#include "WinDinkedit.h"

#include "WinDinkeditDoc.h"
#include "DmodPropertiesDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "Globals.h"
#include "Map.h"

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditDoc

IMPLEMENT_DYNAMIC_CLASS(CWinDinkeditDoc, wxDocument)

BEGIN_EVENT_TABLE(CWinDinkeditDoc, wxDocument)
	//{{AFX_MSG_MAP(CWinDinkeditDoc)
//	ON_COMMAND(ID_DMOD_PROPERTIES, OnDmodProperties)
	//}}AFX_MSG_MAP
END_EVENT_TABLE()

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditDoc construction/destruction

CWinDinkeditDoc::CWinDinkeditDoc()
{
	// TODO: add one-time construction code here
	Modify(false);
}

CWinDinkeditDoc::~CWinDinkeditDoc()
{
}

bool  CWinDinkeditDoc::OnNewDocument()
{
	if (!wxDocument::OnNewDocument())
		return /*FALSE*/0;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return /*TRUE*/1;
}

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditDoc diagnostics

#ifdef _DEBUG
void CWinDinkeditDoc::AssertValid() const
{
	wxDocument::AssertValid();
}

void CWinDinkeditDoc::Dump(CDumpContext& dc) const
{
	wxDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditDoc commands

/*BOOL*/int CWinDinkeditDoc::OnOpenDocument(char* dmod_name) 
{	
	// check if a map exists already and kill it if one does
	if (current_map)
	{
		delete current_map;
		current_map = NULL;
	}

	// dmod being opened has not been modified yet
	Modify(false);

	wxString dmod_path = main_dink_path + Dmod_Name;

	// pass filename to dink game
	current_map = new Map(dmod_path.GetData());
	current_map->finishLoading();
	
	return /*TRUE*/1;
}

/*/\*BOOL*\/int CWinDinkeditDoc::OnSaveDocument(char* lpszPathName) 
{
	if (current_map)
	{
		BeginWaitCursor();
		current_map->save_dmod();
		EndWaitCursor();

		SetModifiedFlag(/\*FALSE*\/0);
	}
	
	return /\*TRUE*\/1;
}*/

bool CWinDinkeditDoc::OnCloseDocument() 
{
	if (current_map)
	{
		delete current_map;
		current_map = NULL;
	}
	
	return wxDocument::OnCloseDocument();
}

/*BOOL*/int CWinDinkeditDoc::CanCloseFrame(wxFrame* pFrame) 
{
	// now close the dmod
	if (current_map && IsModified())
	{
		int result = ::wxMessageBox(wxT("Save changes to dmod?"), wxT("Save Dmod?"),
					    wxYES_NO | wxCANCEL | wxICON_EXCLAMATION);

		if (result == wxYES)
		{
			current_map->save_dmod();
		}
		else if (result == wxNO)
		{
		}
		else if (result == wxCANCEL)
		{
			return /*FALSE*/0;
		}
	}

	return /*TRUE*/1;
}

void CWinDinkeditDoc::OnDmodProperties() 
{
	printf("CWinDinkeditDoc::OnDmodProperties: TODO\n");
// 	DmodPropertiesDialog newdlg(NULL);
// 	newdlg.DoModal();
}

bool CWinDinkeditDoc::OnSaveModified() 
{
	return wxDocument::OnSaveModified();
}
