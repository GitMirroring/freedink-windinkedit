#pragma once



//////////////////
// Status bar with progress control.
//
class CProgStatusBar : public wxStatusBar {
public:
	CProgStatusBar();
	virtual ~CProgStatusBar();
	wxGauge& GetProgressCtrl() {
		return m_wndProgBar;
	}
	void OnProgress(unsigned int pct);
	void SetRange(int min, int max);

protected:
	wxGauge m_wndProgBar;			 // the progress bar
	int OnCreate(LPCREATESTRUCT lpCreateStruct);
	void OnSize(unsigned int nType, int cx, int cy);
	DECLARE_EVENT_TABLE()
	DECLARE_CLASS(CProgStatusBar)
};

