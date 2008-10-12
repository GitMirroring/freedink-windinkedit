#ifndef _OPENDMOD_H
#define _OPENDMOD_H

#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
#include <wx/xrc/xmlres.h>
#include <wx/listbox.h>
//#include <wx/splitter.h>
#include "OpenDmod_Base.h"

class OpenDmod : public OpenDmod_Base
{
public:
	OpenDmod();   // standard constructor
	void setDmodNamePtr(char *buffer);

// Implementation
protected:
	void OnOK(wxCommandEvent &event);
	void OnCancel(wxCommandEvent &event);
	void OnDblclkDmodList(wxCommandEvent &event);
	DECLARE_EVENT_TABLE()
private:
	char *dmod_selected;
};

#endif
