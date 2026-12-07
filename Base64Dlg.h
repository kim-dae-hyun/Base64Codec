// Base64Dlg.h : header file
//

#if !defined(AFX_BASE64DLG_H__95581204_AAAB_4D26_B655_1DC630581870__INCLUDED_)
#define AFX_BASE64DLG_H__95581204_AAAB_4D26_B655_1DC630581870__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CBase64Dlg dialog

class CBase64Dlg : public CDialog
{
// Construction
public:
	CString CStrDecodedData;
	CString CStrEncodedData;
	CBase64Dlg(CWnd* pParent = NULL);	// standard constructor
	void base64e(char *src, char *result, int length);
	bool base64d(char *src, char *result, int *length);
	char lgf_Convert_Hex_FromChar(char input);

// Dialog Data
	//{{AFX_DATA(CBase64Dlg)
	enum { IDD = IDD_BASE64_DIALOG };
	CComboBox	m_combo_encoded_data_type;
	CComboBox	m_combo_decoded_data_type;
	CEdit	m_edit_encoded_data;
	CEdit	m_edit_decoded_data;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBase64Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CBase64Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnButtonEncoding();
	afx_msg void OnButtonDecoding();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BASE64DLG_H__95581204_AAAB_4D26_B655_1DC630581870__INCLUDED_)
