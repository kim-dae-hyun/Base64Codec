; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CBase64Dlg
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "Base64.h"

ClassCount=3
Class1=CBase64App
Class2=CBase64Dlg
Class3=CAboutDlg

ResourceCount=3
Resource1=IDD_ABOUTBOX
Resource2=IDR_MAINFRAME
Resource3=IDD_BASE64_DIALOG

[CLS:CBase64App]
Type=0
HeaderFile=Base64.h
ImplementationFile=Base64.cpp
Filter=N

[CLS:CBase64Dlg]
Type=0
HeaderFile=Base64Dlg.h
ImplementationFile=Base64Dlg.cpp
Filter=D
BaseClass=CDialog
VirtualFilter=dWC
LastObject=CBase64Dlg

[CLS:CAboutDlg]
Type=0
HeaderFile=Base64Dlg.h
ImplementationFile=Base64Dlg.cpp
Filter=D

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308480
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889

[DLG:IDD_BASE64_DIALOG]
Type=1
Class=CBase64Dlg
ControlCount=8
Control1=IDC_STATIC,static,1342308352
Control2=IDC_COMBO_DECODED_DATA_TYPE,combobox,1344339971
Control3=IDC_EDIT_DECODED_DATA,edit,1352728644
Control4=IDC_BUTTON_ENCODING,button,1342242816
Control5=IDC_BUTTON_DECODING,button,1342242816
Control6=IDC_STATIC,static,1342308352
Control7=IDC_COMBO_ENCODED_DATA_TYPE,combobox,1344339971
Control8=IDC_EDIT_ENCODED_DATA,edit,1352728644

