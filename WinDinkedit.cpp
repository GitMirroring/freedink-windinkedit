#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif

#include <wx/docview.h>
// WinDinkedit.cpp : Defines the class behaviors for the application.
//

#include "WinDinkedit.h"

#include "MainFrm.h"
#include "WinDinkeditDoc.h"
#include "LeftView.h"
#include "Globals.h"
#include "Map.h"
#include "OpenDmod.h"
#include "Common.h"
#include "NewDmodDialog.h"
#include "GetFolderDlg.h"

CWinDinkeditApp* dinkedit_app;

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditApp

enum
  {
    ID_NEW_DMOD = wxID_HIGHEST+1
  };

BEGIN_EVENT_TABLE(CWinDinkeditApp, wxApp)
	//{{AFX_MSG_MAP(CWinDinkeditApp)
	ON_COMMAND(wxID_ABOUT, OnAppAbout)
	ON_COMMAND(ID_NEW_DMOD, OnNewDmod)
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinDinkeditApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinDinkeditApp::OnFileOpen)
END_EVENT_TABLE()

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditApp construction

CWinDinkeditApp::CWinDinkeditApp()
{
	
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CWinDinkeditApp object

CWinDinkeditApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditApp initialization

bool CWinDinkeditApp::OnInit()
{
	m_docManager = new wxDocManager();

	char app_path[256];

	// get the path to the WDE directory
	if (GetCurrentDirectory(MAX_PATH, app_path) == NULL)
	{
		return false;
	}

	WDE_path = app_path;
	WDE_path += "\\";
	
	// get the dink directory path

	// first check in the dinksmallwood.ini file
	if (readDinkIni(app_path) == false)
	{
		for (int i = strlen(app_path) - 2; i > 0; i--)
		{
			if (app_path[i] == '\\')
			{
				break;
			}
			app_path[i] = 0;
		}
	}

	dink_path = main_dink_path = app_path;
	dink_path += "dink\\";


	// check to make sure we have the right directory
	FILE* stream;

	char buffer[MAX_PATH];

	sprintf(buffer, "%sdink.exe", app_path);

	while ((stream = fopen(buffer, "rb")) == NULL)
	{
		wxMessageBox(NULL, "The Dink.exe program was unable to be located. Please locate the file.", NULL,NULL);
		// failed to open dink.exe, path is wrong
		CGetFolderDlg newdlg;
		int retcode = newdlg.DoModal();

		if (retcode == wxCANCEL)
		{
			wxMessageBox(NULL, "Please run the dink game to restore the path.", "Error", wxOK);
			exit(1);
			break;
		} else {
			strcpy(buffer, newdlg.m_strFolderPath);
			
			writeDinkIni(buffer);

			if (buffer[strlen(buffer) - 1] != '\\')
				sprintf(buffer, "%s\\", buffer);

			strcpy(app_path, buffer);

			dink_path = main_dink_path = buffer;
			dink_path += "dink\\";

			sprintf(buffer, "%sdink.exe", app_path);
		}
		
	}

	fclose(stream);


	// Change the registry key under which our settings are stored.
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization.
	SetRegistryKey(_T("WinDinkedit"));

	LoadStdProfileSettings();  // Load standard INI file options (including MRU (ie most recently used files))

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	wxDocTemplate* pDocTemplate;
	pDocTemplate = new wxDocTemplate(
		m_docManager, "D-Mod", "*", "", "", "Name-for-Doc", "Name-for-View",
		CLASSINFO(CWinDinkeditDoc),
		CLASSINFO(CLeftView));
	AddDocTemplate(pDocTemplate);

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	bool open_file = false;
	if (cmdInfo.m_nShellCommand == CCommandLineInfo::FileOpen)
	{
		open_file = true;
		strcpy(buffer, cmdInfo.m_strFileName); 
	}

	cmdInfo.m_nShellCommand = CCommandLineInfo::FileNew;

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return /*FALSE*/0;

	// The one and only window has been initialized, so show and update it.
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();
	
	if (open_file)
	{
		OpenDocumentFile(buffer);
	}

	return /*TRUE*/1;
}

int CWinDinkeditApp::OnExit()
{
	delete wxDocManager;
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public wxDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(wxValidator* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_EVENT_TABLE()
public:
	void OnFileRund();
	void OnFileRundinkedit();
};

CAboutDlg::CAboutDlg() : wxDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(wxValidator* pDX)
{
	wxDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_EVENT_TABLE(CAboutDlg, wxDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_EVENT_TABLE()


/////////////////////////////////////////////////////////////////////////////
// CWinDinkeditApp message handlers

void CWinDinkeditApp::OnFileOpen()
{
	char dmod_name[256];

	// create the open dmod dialog box
	OpenDmod newdlg(NULL);

	// give the dialog a pointer to the dmod_name buffer
	newdlg.setDmodNamePtr(dmod_name);

	int retcode = newdlg.DoModal();

	if (retcode == wxOK)
	{
		OpenDocumentFile(dmod_name);
	}
}

wxDocument* CWinDinkeditApp::OpenDocumentFile(char* file_name) 
{
	char buffer[MAX_PATH];
	strcpy(buffer, file_name);
	
	Dmod_Name = getDmodName(buffer);

	return wxApp::OpenDocumentFile(Dmod_Name.GetBuffer(0));
}

IMPLEMENT_APP(CWinDinkEdit)
