// Base64Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "Base64.h"
#include "Base64Dlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define STRING_TYPE	0
#define HEX_TYPE	1

#define LITTLE_ENDIAN
#define FAST_CODEC
#define CPP_STYLE

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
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
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBase64Dlg dialog

CBase64Dlg::CBase64Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBase64Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBase64Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CBase64Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBase64Dlg)
	DDX_Control(pDX, IDC_COMBO_ENCODED_DATA_TYPE, m_combo_encoded_data_type);
	DDX_Control(pDX, IDC_COMBO_DECODED_DATA_TYPE, m_combo_decoded_data_type);
	DDX_Control(pDX, IDC_EDIT_ENCODED_DATA, m_edit_encoded_data);
	DDX_Control(pDX, IDC_EDIT_DECODED_DATA, m_edit_decoded_data);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CBase64Dlg, CDialog)
	//{{AFX_MSG_MAP(CBase64Dlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_ENCODING, OnButtonEncoding)
	ON_BN_CLICKED(IDC_BUTTON_DECODING, OnButtonDecoding)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBase64Dlg message handlers

BOOL CBase64Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	m_combo_decoded_data_type.SetCurSel(0);
	m_combo_encoded_data_type.SetCurSel(0);
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CBase64Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CBase64Dlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CBase64Dlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}


static const char MimeBase64[] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H',
    'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
    'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X',
    'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f',
    'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n',
    'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
    'w', 'x', 'y', 'z', '0', '1', '2', '3',
    '4', '5', '6', '7', '8', '9', '+', '/'
};
 
static int DecodeMimeBase64[256] = {
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,
    52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1,
    -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,
    15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
    -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
    41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
};
 
typedef union{
	struct{
#ifdef LITTLE_ENDIAN
		unsigned char c1,c2,c3;
#else
		unsigned char c3,c2,c1;
#endif
	};
	struct{
#ifdef LITTLE_ENDIAN
		unsigned int e1:6,e2:6,e3:6,e4:6;
#else
		unsigned int e4:6,e3:6,e2:6,e1:6;
#endif
	};
} BF;
 




#ifdef FAST_CODEC
void CBase64Dlg::base64e(char *src, char *result, int length){
    int i, j = 0;
	int triple_length;
    BF temp;
	triple_length = (length/3)*3;
    for(i = 0 ; i < triple_length ; i+=3, j+=4){
        temp.c3 = src[i];
		temp.c2 = src[i+1];
		temp.c1 = src[i+2];
        result[j]   = MimeBase64[temp.e4];
        result[j+1] = MimeBase64[temp.e3];
        result[j+2] = MimeBase64[temp.e2];
        result[j+3] = MimeBase64[temp.e1];
    }

	switch(length % 3)
	{
		case 1:
			temp.c3 = src[i];
			temp.c2 = 0;
			temp.c1 = 0;
			result[j]	= MimeBase64[temp.e4];
			result[j+1] = MimeBase64[temp.e3];
			result[j+2] = '=';
			result[j+3] = '=';
			j+=4;
			break;

		case 2:
			temp.c3 = src[i];
			temp.c2 = src[i+1];
			temp.c1 = 0;
			result[j]	= MimeBase64[temp.e4];
			result[j+1] = MimeBase64[temp.e3];
			result[j+2] = MimeBase64[temp.e2];
			result[j+3] = '=';
			j+=4;
			break;
	}

	result[j]=NULL;  //String 기반일 경우 추가 해야 함..
}
#else
void CBase64Dlg::base64e(char *src, char *result, int length){
    int i, j = 0;
    BF temp;
 
    for(i = 0 ; i < length ; i+=3, j+=4){
        temp.c3 = src[i];
        if((i+1) > length) temp.c2 = 0;
        else temp.c2 = src[i+1];
        if((i+2) > length) temp.c1 = 0;
        else temp.c1 = src[i+2];
 
        result[j]   = MimeBase64[temp.e4];
        result[j+1] = MimeBase64[temp.e3];
        result[j+2] = MimeBase64[temp.e2];
        result[j+3] = MimeBase64[temp.e1];
 
        if((i+2) > length) result[j+2] = '=';
        if((i+3) > length) result[j+3] = '=';
    }
	result[j]=NULL;  //String 기반일 경우 추가 해야 함..
}
#endif
 
#ifdef FAST_CODEC
bool CBase64Dlg::base64d(char *src, char *result, int *length){
    int i, j = 0, fixed_src_length, blank = 0;
    BF temp;
	if(strlen(src)%4 != 0)	//not base64 encoding..
		return false;

	fixed_src_length = strlen(src) -4;
	
    for(i = 0, j = 0; i < fixed_src_length ; i+=4, j+=3){
        temp.e4 = DecodeMimeBase64[src[i]];
        temp.e3 = DecodeMimeBase64[src[i+1]];
		temp.e2 = DecodeMimeBase64[src[i+2]];
		temp.e1 = DecodeMimeBase64[src[i+3]];
        
		//if(temp.e1 == 0x3F || temp.e2 == 0x3F || temp.e3 == 0x3F || temp.e4 == 0x3F)
		//	return false;

		result[j]   = temp.c3;
        result[j+1] = temp.c2;
        result[j+2] = temp.c1;
	}
	
	temp.e4 = DecodeMimeBase64[src[i]];
	temp.e3 = DecodeMimeBase64[src[i+1]];


	if(src[i+2] == '='){
	temp.e2 = 0;
	blank++;
	} else temp.e2 = DecodeMimeBase64[src[i+2]];
	if(src[i+3] == '='){
	temp.e1 = 0;
	blank++;
	} else temp.e1 = DecodeMimeBase64[src[i+3]];

	if(temp.e1 == 0x3F || temp.e2 == 0x3F || temp.e3 == 0x3F || temp.e4 == 0x3F)
		return false;


	result[j]   = temp.c3;
	result[j+1] = temp.c2;
	result[j+2] = temp.c1;

	*length = j + 3 -blank;
	result[*length] = NULL;//String 기반일 경우 추가 해야 함..
	return true;
}

#else
bool CBase64Dlg::base64d(char *src, char *result, int *length){
    int i, j = 0, src_length, blank = 0;
    BF temp;
 
    src_length = strlen(src);
 	if(strlen(src)%4 != 0)	//not base64 encoding..
		return false;

    for(i = 0 ; i < src_length ; i = i+4, j = j+3){
        temp.e4 = DecodeMimeBase64[src[i]];
        temp.e3 = DecodeMimeBase64[src[i+1]];
        if(src[i+2] == '='){
            temp.e2 = 0;
            blank++;
        } else temp.e2 = DecodeMimeBase64[src[i+2]];
        if(src[i+3] == '='){
            temp.e1 = 0;
            blank++;
        } else temp.e1 = DecodeMimeBase64[src[i+3]];
 
        result[j]   = temp.c3;
        result[j+1] = temp.c2;
        result[j+2] = temp.c1;
    }

	*length = j-blank;
	result[*length] = NULL;//String 기반일 경우 추가 해야 함..
	return true;
}

#endif


char CBase64Dlg::lgf_Convert_Hex_FromChar(char input)
{
	if(input >= '0' && input <='9')
		return input-'0';
	else if	(input >= 'A' && input <='F')
		return input-'A' + 0xA;
	else if	(input >= 'a' && input <='f')
		return input-'a' + 0xA;
	else
		return -1;
}

void CBase64Dlg::OnButtonEncoding() 
{
	// TODO: Add your control notification handler code here
#ifdef CPP_STYLE
	int index;
	char tempch;
	char *encoded_data_ptr;
	
	if(m_combo_decoded_data_type.GetCurSel() == 0)// String
		m_edit_decoded_data.GetWindowText(CStrDecodedData);
	else
	{
		CString CStrInputData;
		m_edit_decoded_data.GetWindowText(CStrInputData);
		CStrInputData.Replace("0x", "");
		CStrInputData.Replace("0X", "");
		CStrInputData.Replace(",", "");
		CStrInputData.Replace("\r", "");
		CStrInputData.Replace("\n", "");
		CStrInputData.Replace(" ", "");

		CStrDecodedData.Empty();
		for(index =0; index< CStrInputData.GetLength()/2; index++)
		{
			if(lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index)) == -1 || lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index+1)) == -1)
			{
				m_edit_encoded_data.SetWindowText(_T("Decoded Data is not a HEX code !!"));
				return;
			}

			tempch = (lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index)) <<4) + lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index+1));
			//CStrDecodedData.Insert(index, tempch);
			CStrDecodedData += tempch;
		}
	}

	encoded_data_ptr = (char*)malloc((CStrDecodedData.GetLength() +2)/ 3 * 4 +1);
	base64e((LPSTR)(LPCTSTR)CStrDecodedData , encoded_data_ptr , CStrDecodedData.GetLength());

	CStrEncodedData.Format(_T("%s"), encoded_data_ptr);
	//CStrEncodedData = _T(encoded_data_ptr);
	
	if(m_combo_encoded_data_type.GetCurSel() == 0)// String
		m_edit_encoded_data.SetWindowText(CStrEncodedData);
	else
	{
		CString CStrOutput;
		char buffer[3];

		sprintf(buffer, "%02X", (unsigned char)CStrEncodedData.GetAt(0));
		CStrOutput = buffer;
		
		for(index = 1; index < CStrEncodedData.GetLength(); index++)
		{
			sprintf(buffer, " %02X", (unsigned char)CStrEncodedData.GetAt(index));

			//CStrOutput.Insert(3*index, buffer);
			CStrOutput += buffer;
		}

		m_edit_encoded_data.SetWindowText(CStrOutput);
	}

	free(encoded_data_ptr);
#else
	CString CStrDecodedData;
	CString CStrEncodedData;

	char *EncodedData_Ptr;

	int DecodedData_Len;
	DecodedData_Len = m_edit_decoded_data.GetWindowTextLength();
	EncodedData_Ptr = (char*)malloc(((DecodedData_Len-1)/3 +1) * 4 + 1);
	m_edit_decoded_data.GetWindowText(CStrDecodedData);

	base64e((LPSTR)(LPCTSTR)CStrDecodedData , EncodedData_Ptr , DecodedData_Len);
	CStrEncodedData.Format("%s", EncodedData_Ptr);
	m_edit_encoded_data.SetWindowText(CStrEncodedData);
	free(EncodedData_Ptr);
#endif
}






void CBase64Dlg::OnButtonDecoding() 
{
	// TODO: Add your control notification handler code here
#ifdef CPP_STYLE
	int index;
	char tempch;
	int Length;
	char *decoded_data_ptr;

	if(m_combo_encoded_data_type.GetCurSel() == 0)// String
		m_edit_encoded_data.GetWindowText(CStrEncodedData);
	else
	{
		CString CStrInputData;
		m_edit_encoded_data.GetWindowText(CStrInputData);
		for(index = CStrInputData.GetLength() -1; index >= 0; index--)
		{	
			if(CStrInputData.GetAt(index) == ' ')
				CStrInputData.Delete(index);
		}
		CStrEncodedData.Empty();

		for(index =0; index< CStrInputData.GetLength()/2; index++)
		{
			if(lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index)) == -1 || lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index+1)) == -1)
			{
				m_edit_decoded_data.SetWindowText(_T("Encoded Data is not a HEX code !!"));
				return;
			}

			tempch = (lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index)) <<4) + lgf_Convert_Hex_FromChar(CStrInputData.GetAt(2*index+1));
			CStrEncodedData += tempch;
		}
	}
	decoded_data_ptr = (char*)malloc(CStrEncodedData.GetLength() + 8);

	CStrEncodedData.Replace("\n", "");
	CStrEncodedData.Replace("\r", "");
	CStrEncodedData.Replace(" ", "");
	
	if(base64d((LPSTR)(LPCTSTR)CStrEncodedData , decoded_data_ptr , &Length) == false)
	{
		m_edit_decoded_data.SetWindowText(_T("Encoded Data is not a Base64 code !!"));
		return;
	}

	//CStrDecodedData = _T(decoded_data_ptr);
	CStrDecodedData.Format(_T("%s"), decoded_data_ptr);

	if(m_combo_decoded_data_type.GetCurSel() == 0)// String
		m_edit_decoded_data.SetWindowText(CStrDecodedData);
	else
	{
		CString CStrOutput;
		char buffer[8];

		for(index = 0; index < Length - 1; index++)
		{
			sprintf(buffer, "0x%02X, ", (unsigned char)decoded_data_ptr[index]);
			CStrOutput += buffer;
			if(index%8 == 7)
				CStrOutput += "\r\n";
		}
		sprintf(buffer, "0x%02X", (unsigned char)decoded_data_ptr[index]);
		CStrOutput += buffer;

		m_edit_decoded_data.SetWindowText(CStrOutput);
	}
	free(decoded_data_ptr);
#else

	CString CStrDecodedData;
	CString CStrEncodedData;
	int Length;
	m_edit_encoded_data.GetWindowText(CStrEncodedData);
	base64d((LPSTR)(LPCTSTR)CStrEncodedData , (LPSTR)(LPCTSTR)CStrDecodedData , &Length);
	m_edit_decoded_data.SetWindowText(CStrDecodedData);

#endif
}


BOOL CBase64Dlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if( pMsg->message == WM_KEYDOWN )
	 {
		  if( pMsg->wParam == VK_RETURN )
		  {
			   return TRUE;
		  }
		  //if(m_edit_decoded_data.GetCaretPos()
	 } 

	return CDialog::PreTranslateMessage(pMsg);
}

