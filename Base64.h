// Base64.h : main header file for the BASE64 application
//

#if !defined(AFX_BASE64_H__8DA7C7A9_A167_471C_817B_7F9A166E068F__INCLUDED_)
#define AFX_BASE64_H__8DA7C7A9_A167_471C_817B_7F9A166E068F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CBase64App:
// See Base64.cpp for the implementation of this class
//

class CBase64App : public CWinApp
{
public:
	CBase64App();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBase64App)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CBase64App)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BASE64_H__8DA7C7A9_A167_471C_817B_7F9A166E068F__INCLUDED_)
