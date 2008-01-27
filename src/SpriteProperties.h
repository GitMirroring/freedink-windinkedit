#if !defined(AFX_SPRITEPROPERTIES_H__A1309542_D3A4_11D4_9600_00A0C9A2392A__INCLUDED_)
#define AFX_SPRITEPROPERTIES_H__A1309542_D3A4_11D4_9600_00A0C9A2392A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SpriteProperties.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SpriteProperties dialog

class Sprite;

class SpriteProperties : public wxDialog
{
// Construction
public:
	SpriteProperties(wxWindow* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(SpriteProperties)
	enum { IDD = IDD_SPRITE_PROPERTIES };
	int		m_x;
	int		m_y;
	int		m_vision;
	int		m_touch_damage;
	wxString	m_script;
	/*BOOL*/int	m_nohit;
	/*BOOL*/int	m_hard;
	/*BOOL*/int	m_enable_warp;
	int		m_base_walk;
	int		m_base_death;
	int		m_base_attack;
	int		m_depth_que;
	int		m_base_idle;
	int		m_type;
	unsigned int	m_experience;
	unsigned int	m_defense;
	unsigned int	m_hitpoints;
	unsigned int	m_sequence;
	unsigned int	m_size;
	unsigned int	m_sound;
	unsigned int	m_speed;
	unsigned int	m_frame;
	unsigned int	m_timing;
	unsigned int	m_touch_sequence;
	unsigned int	m_warp_screen;
	unsigned int	m_warp_x;
	unsigned int	m_warp_y;
	int		m_brain;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SpriteProperties)
	protected:
	virtual void DoDataExchange(wxValidator* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
	void loadSpriteData(Sprite* cur_sprite);
	void saveSpriteData();

private:
	Sprite* sprite_selected;

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SpriteProperties)
	void OnEditSpriteScript();
	//}}AFX_MSG
	DECLARE_EVENT_TABLE()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SPRITEPROPERTIES_H__A1309542_D3A4_11D4_9600_00A0C9A2392A__INCLUDED_)
