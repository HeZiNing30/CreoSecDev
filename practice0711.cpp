// practice0711.cpp : 定义 DLL 的导出函数。

#include "pch.h"
#include "framework.h"
#include "practice0711.h"
#include "CountSolidSize.h"
#include <ProToolkit.h>
#include <stdio.h>
#include <stdlib.h>
#include "ModifyAssemblyDis.h"
#include "CreateFeature.h"

#include <metahost.h>
#pragma comment(lib, "mscoree.lib")

//using namespace std;

DWORD CallCSharpFun(LPCWSTR DotNetVer, LPCWSTR DLLfile, LPCWSTR NameSpace, LPCWSTR FunctionName, LPCWSTR Param)
{
	//AFX_MANAGE_STATE(AfxGetStaticModuleState());
	HRESULT hr;
	ICLRMetaHost* pMetaHost = NULL;
	ICLRRuntimeInfo* pRuntimeInfo = NULL;
	ICLRRuntimeHost* pClrRuntimeHost = NULL;
	DWORD pReturnValue;

	hr = CLRCreateInstance(CLSID_CLRMetaHost, IID_PPV_ARGS(&pMetaHost));
	hr = pMetaHost->GetRuntime(DotNetVer, IID_PPV_ARGS(&pRuntimeInfo));
	hr = pRuntimeInfo->GetInterface(CLSID_CLRRuntimeHost, IID_PPV_ARGS(&pClrRuntimeHost));
	hr = pClrRuntimeHost->Start();
	hr = pClrRuntimeHost->ExecuteInDefaultAppDomain(DLLfile, NameSpace, FunctionName, Param, &pReturnValue);

	pMetaHost->Release();
	pRuntimeInfo->Release();
	pClrRuntimeHost->Release();

	return pReturnValue;
}
void ShowCSharpDlg()
{
	LPCWSTR DotNetVer, DLLfile, NameSpace, FunctionName, Param;
	DotNetVer = L"v4.0.30319";
	DLLfile = L"D:\\dailyFile\\creotest\\bin\\Debug\\creotest.dll";
	NameSpace = L"CreoUIClass.MainForm";
	FunctionName = L"ShowWindow";
	Param = L"test";
	CallCSharpFun(DotNetVer, DLLfile, NameSpace, FunctionName, Param);
}

static uiCmdAccessState AccessAvailable(uiCmdAccessMode access_mode)
{
	return ACCESS_AVAILABLE;
}
ProError MenuActionFuncStart()
{
	//ProFileName MsgFile;
	//ProStringToWstring(MsgFile, (char*)"D://learn&summary//CreoSecDevelopment//practice0711//TRCAD//text//msg.txt");
	//ProMessageDisplay(MsgFile, (char*)"CreoMenuExample");  // 类型匹配，无报错
	// 电抗器工具
	//ShowCSharpDlg();

	auto pra2 = std::make_shared<CreateFeature>();
	pra2->CreateModelFeature();

	return PRO_TK_NO_ERROR;
}
ProError InitUI()
{
	ProFileName MsgFile;
	ProStringToWstring(MsgFile, (char*)"D://learn&summary//CreoSecDevelopment//practice0711//text//msg.txt");
	ProMessageDisplay(MsgFile, (char*)"CreoMenuExample");  // 类型匹配，无报错

	uiCmdCmdId PushtBtn_SyncMode_cmd_id;
	ProError sta3 = ProMenubarMenuAdd((char*)"CreoMenuExampleLabel", (char*)"CreoMenuExample", NULL, PRO_B_TRUE, MsgFile);
	if (sta3 != PRO_TK_NO_ERROR) return sta3;
	//ProMenubarmenuMenuAdd((char*)"CreoMenuExample", (char*)"MainMenu", (char*)"MainMenu", NULL, PRO_B_TRUE, MsgFile);
	// 大坑，uiCmdCmdActFn 是指针类型，传的是函数指针，不是回调函数
	sta3 = ProCmdActionAdd((char*)"CreoMenuExample_Act", (uiCmdCmdActFn)MenuActionFuncStart, uiCmdPrioDefault, AccessAvailable, PRO_B_FALSE, PRO_B_TRUE, &PushtBtn_SyncMode_cmd_id);
	if (sta3 != PRO_TK_NO_ERROR) return sta3;
	sta3 = ProMenubarmenuPushbuttonAdd((char*)"CreoMenuExampleLabel", (char*)"PushBtnShowSize", (char*)"MainMenuItem", (char*)"MainMenuItem", NULL, PRO_B_TRUE, PushtBtn_SyncMode_cmd_id, MsgFile);
	if (sta3 != PRO_TK_NO_ERROR) return sta3;
	//sta3 = ProCmdIconSet(PushtBtn_SyncMode_cmd_id, nullptr);
	//if (sta3 != PRO_TK_NO_ERROR) return sta3;
	//return status1, status2;
}

extern "C" int user_initialize()
{
	//ProBoolean is_active;
	//std::unique_ptr<Pra> pra1(new Pra());
	//ProError status1 = pra1->ShowSimpleOKDialog(PROUIMESSAGE_INFO, L"Hello", L"Hello World!");

	//std::unique_ptr<Pra> pra2(new Pra());
	//ProError sta =  ProSectionIsActive(&is_active);
	//ProError status2 = pra2->ShowSimpleOKDialog(PROUIMESSAGE_INFO, L"Section", (const wchar_t*)(is_active == PRO_B_TRUE ? "1" : "2"));

	return InitUI();
}


extern "C" void user_terminate() {}

ProError Pra::ShowSimpleOKDialog(ProUIMessageType messageType, const wchar_t* dialogTitle, const wchar_t* Message)
{
	// 存储对话框按钮的数组
	ProUIMessageButton* buttons;  
	// 存储用户点击的按钮
	ProUIMessageButton user_choice;
	//初始化按钮
	//分配了一个数组，数组名buttons
	ProError resultArrayAlloc = ProArrayAlloc(1, sizeof(ProUIMessageButton), 1, (ProArray*)&buttons); //ProArrayAlloc：Creo 的动态数组分配函数(参数 1：初始元素数量（1 个按钮),
	                                                                                                 //参数 2：每个元素的大小（ProUIMessageButton类型的大小）
	                                                                                                //参数 3：每次扩展的增量（1）,参数 4：指向数组指针的指针
	if (resultArrayAlloc != PRO_TK_NO_ERROR) return resultArrayAlloc;
	//设置唯一按钮为"确定"
	buttons[0] = PRO_UI_MESSAGE_OK;
	//参数1：对话框类型（如信息、警告、错误），参数2：对话框标题，参数3：对话框内容，参数4：自定义按钮数组，参数5：默认选中的按钮，参数6：存储用户选择的结果
	ProError result = ProUIMessageDialogDisplay(messageType,
		(wchar_t*)dialogTitle,
		(wchar_t*)Message,
		buttons,
		PRO_UI_MESSAGE_OK,
		&user_choice);
	ProArrayFree((ProArray*)&buttons);
	return result;
}

std::string Pra::WCharArrToUtf8String(const wchar_t* wchar_arr)
{
	if (wchar_arr == nullptr)
	{
		return "";
	}

	// CP_UTF8: 使用 UTF-8 编码
	// -1: 自动计算宽字符数组的长度（要求数组以 null 结尾）
	int required_size = WideCharToMultiByte(CP_UTF8, 0, wchar_arr, -1, nullptr, 0, nullptr, nullptr);
	if (required_size == 0)
	{
		// 转换失败
		return "";
	}

	// 分配足够的内存（+1 是为了 null 结束符，虽然 WideCharToMultiByte 会自动添加）
	std::vector<char> mb_buffer(required_size);

	int result = WideCharToMultiByte(CP_UTF8, 0, wchar_arr, -1, mb_buffer.data(), required_size, nullptr, nullptr);
	if (result == 0)
	{
		// 转换失败
		return "";
	}

	// 从 char 数组创建 std::string
	return std::string(mb_buffer.data());
}

std::string Pra::WCharToWinString(const wchar_t* wchar_arr) {
	// 1. 处理空指针
	if (!wchar_arr) {
		std::cerr << "错误：输入的 wchar_t* 为空指针！" << std::endl;
		return "";
	}

	// 2. 第一步：获取转换所需的多字节字符数（+1 预留 \0 结束符）
	int buf_size = WideCharToMultiByte(
		CP_UTF8,        // 目标编码页（CP_UTF8 或 CP_ACP）
		0,                // 转换标志（0=默认，无特殊处理）
		wchar_arr,        // 输入宽字符数组
		-1,               // 输入长度（-1=自动计算，包含 \0 结束符）
		nullptr,          // 输出缓冲区（先设为 NULL，仅获取大小）
		0,                // 输出缓冲区大小（0=仅获取大小）
		nullptr,          // 无效字符替换（NULL=用系统默认替换字符）
		nullptr           // 是否使用替换字符（NULL=忽略）
	);

	// 检查获取大小是否失败
	if (buf_size == 0) {
		std::cerr << "获取转换缓冲区大小失败，错误码：" << GetLastError() << std::endl;
		return "";
	}

	// 3. 第二步：分配缓冲区（用 std::vector 管理内存，自动释放）
	std::vector<char> mb_buf(buf_size);

	// 执行转换
	int result = WideCharToMultiByte(
		CP_UTF8,
		0,
		wchar_arr,
		-1,
		mb_buf.data(),    // 输出缓冲区（vector 的原始数据指针）
		buf_size,         // 缓冲区大小
		nullptr,
		nullptr
	);

	// 检查转换是否失败
	if (result == 0) {
		std::cerr << "宽字符转换失败，错误码：" << GetLastError() << std::endl;
		return "";
	}

	// 4. 从缓冲区创建 std::string（自动忽略多余的 \0 结束符）
	return std::string(mb_buf.data());
}