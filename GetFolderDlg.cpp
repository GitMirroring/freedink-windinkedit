#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
// GetFolderDlg.cpp : implementation file
//


#include "GetFolderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

/////////////////////////////////////////////////////////////////////////////
// CGetFolderDlg dialog

CGetFolderDlg::CGetFolderDlg(wxWindow* pParent /*=NULL*/)
	: wxDialog(CGetFolderDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGetFolderDlg)
	m_strFolderPath = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = ::wxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CGetFolderDlg::DoDataExchange(wxValidator* pDX)
{
	wxDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGetFolderDlg)
	DDX_Text(pDX, IDC_ED_FOLDER, m_strFolderPath);
	//}}AFX_DATA_MAP
}

BEGIN_EVENT_TABLE(CGetFolderDlg, wxDialog)
	//{{AFX_MSG_MAP(CGetFolderDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	EVT_BUTTON(ID_GETFOLDER, OnGetfolder)
	//}}AFX_MSG_MAP
END_EVENT_TABLE()

/////////////////////////////////////////////////////////////////////////////
// CGetFolderDlg message handlers

/*BOOL*/int CGetFolderDlg::InitDialog()
{
	wxDialog::InitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, /*TRUE*/1);			// Set big icon
	SetIcon(m_hIcon, /*FALSE*/0);		// Set small icon
	
	// TODO: Add extra initialization here
	
	return /*TRUE*/1;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CGetFolderDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		wxRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		wxDialog::OnPaint();
	}
}

// // The system calls this to obtain the cursor to display while the user drags
// //  the minimized window.
// HCURSOR CGetFolderDlg::OnQueryDragIcon()
// {
// 	return (HCURSOR) m_hIcon;
// }


//*********************************************************************************
// Function name		- GetFolder
// Description			- Get a folder path
// Дата модификации		- 25.09.2000
// Кем модифицирована	- S. Sokolenko
// In					-
//						  strSelectedFolder - reference to string for store folder path
// Out				-
//						  lpszTitle - title for caption
//						  hwndOwner - reference to parent window 
//						  strRootFolder - root folder 
//						  strStartFolder - current foldet
// Return				- /*TRUE*/1 if user select OK, else /*FALSE*/0.
//*********************************************************************************
wxString strTmpPath;

int CALLBACK BrowseCallbackProc(HWND hwnd, unsigned int uMsg, LPARAM lParam, LPARAM lpData)
{
	TCHAR szDir[MAX_PATH];
	switch(uMsg){
	case BFFM_INITIALIZED:
		if (lpData){
			strcpy(szDir, strTmpPath.GetBuffer(strTmpPath.GetLength()));
			SendMessage(hwnd,BFFM_SETSELECTION,/*TRUE*/1,(LPARAM)szDir);
		}
		break;
	case BFFM_SELCHANGED: {
	   if (SHGetPathFromIDList((LPITEMIDLIST) lParam ,szDir)){
		  SendMessage(hwnd,BFFM_SETSTATUSTEXT,0,(LPARAM)szDir);
	   }
	   break;
	}
	default:
	   break;
	}
         
	return 0;
}

/*BOOL*/int GetFolder(wxString* strSelectedFolder,
				   const char* lpszTitle,
				   const HWND hwndOwner, 
				   const char* strRootFolder, 
				   const char* strStartFolder)
{
	char pszDisplayName[MAX_PATH];
	LPITEMIDLIST lpID;
	BROWSEINFOA bi;
	
	bi.hwndOwner = hwndOwner;
	if (strRootFolder == NULL){
		bi.pidlRoot = NULL;
	}else{
	   LPITEMIDLIST  pIdl = NULL;
	   IShellFolder* pDesktopFolder;
	   char          szPath[MAX_PATH];
	   OLECHAR       olePath[MAX_PATH];
	   ULONG         chEaten;
	   ULONG         dwAttributes;

	   strcpy(szPath, (char*)strRootFolder);
	   if (SUCCEEDED(SHGetDesktopFolder(&pDesktopFolder)))
	   {
		   MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, szPath, -1, olePath, MAX_PATH);
		   pDesktopFolder->ParseDisplayName(NULL, NULL, olePath, &chEaten, &pIdl, &dwAttributes);
		   pDesktopFolder->Release();
	   }
	   bi.pidlRoot = pIdl;
	}
	bi.pszDisplayName = pszDisplayName;
	bi.lpszTitle = lpszTitle;
	bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_STATUSTEXT;
	bi.lpfn = BrowseCallbackProc;
	if (strStartFolder == NULL){
		bi.lParam = /*FALSE*/0;
	}else{
		strTmpPath.Format("%s", strStartFolder);
		bi.lParam = /*TRUE*/1;
	}
	bi.iImage = NULL;
	lpID = SHBrowseForFolderA(&bi);
	if (lpID != NULL){
		/*BOOL*/int b = SHGetPathFromIDList(lpID, pszDisplayName);
		if (b == /*TRUE*/1){
			strSelectedFolder->Format("%s",pszDisplayName);
			return /*TRUE*/1;
		}
	}else{
		strSelectedFolder->Empty();
	}
	return /*FALSE*/0;
}

void CGetFolderDlg::OnGetfolder() 
{
	wxString strFolderPath;
	if (GetFolder(&strFolderPath, "Please select the folder.", this->m_hWnd, NULL, NULL)){
		if (!strFolderPath.IsEmpty()){
			m_strFolderPath = strFolderPath;
			UpdateData(/*FALSE*/0);
		}
	}
}
