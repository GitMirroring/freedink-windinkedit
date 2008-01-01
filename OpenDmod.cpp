#include "WinDinkedit.h"
#include "OpenDmod.h"
//#include "Common.h"
#include "Globals.h"

#include "wx/xrc/xmlres.h"

OpenDmod::OpenDmod()
{
  //createDmodList(main_dink_path.GetData(), &m_dmod_list);
}

BEGIN_EVENT_TABLE(OpenDmod, OpenDmod_Base)
  EVT_BUTTON(XRCID("wxID_OK"), OpenDmod::OnOK)
  EVT_BUTTON(XRCID("wxID_CANCEL"), OpenDmod::OnCancel)
  EVT_LISTBOX_DCLICK(XRCID("m_dmod_list"), OpenDmod::OnDblclkDmodList)
END_EVENT_TABLE()

/////////////////////////////////////////////////////////////////////////////
// OpenDmod message handlers

void OpenDmod::setDmodNamePtr(char *buffer)
{
	dmod_selected = buffer;
}

// open the dmod
void OpenDmod::OnOK(wxCommandEvent &event)
{
	// return if an invalid dmod name is selected
	if (m_dmod_list->GetSelection() == wxNOT_FOUND)
	{
	  wxMessageBox(_("Please select a dmod from the list"), _("Error"), wxOK);
		return;
	}

	wxString dmod_name_entered;
	dmod_name_entered = m_dmod_list->GetStringSelection();
	
	strcpy(dmod_selected, dmod_name_entered.fn_str());

//	wxDialog::OnOK();
}

/**
 * Clicked the cancel button
 */
void OpenDmod::OnCancel(wxCommandEvent &event)
{
}

// open the dmod
void OpenDmod::OnDblclkDmodList(wxCommandEvent &event) 
{
	OnOK(event);
}
