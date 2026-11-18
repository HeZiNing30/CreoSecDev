#include "pch.h"
#include "framework.h"
#include "CountSolidSize.h"
#include "vector"
#include "practice0711.h"

using namespace std;



void SelfCountSolidSize::ShowProMdlCurrnetGet() {
	ProError status;
	ProMdl mdl;
	ProMdlType mdl_type; // 用于存储模型类型
	Pro3dPnt outline[2];
	status = ProMdlCurrentGet(&mdl);

	ProFileName MsgFile;
	ProStringToWstring(MsgFile, (char*)"D://learn&summary//CreoSecDevelopment//practice0711//TRCAD//text//msg.txt");


	if (mdl == nullptr)
	{		
		ProMessageDisplay(MsgFile, (char*)"SelfWarning", status);
		return;
	}
	else
	{
		ProMessageDisplay(MsgFile, (char*)"SelfAccess");		
	}

	status = ProMdlTypeGet(mdl, &mdl_type);
	if (status != PRO_TK_NO_ERROR || mdl_type != PRO_MDL_PART) {
		ProMessageDisplay(MsgFile, (char*)"NotSolid"); // 新增：非实体类型提示
		return;
	}

	ProMdldata mdl_Data;
	//status = ProMdlDataGet(mdl, &mdl_Data);
	status = ProSolidOutlineGet((ProSolid)mdl, outline);
	if (status != PRO_TK_NO_ERROR) {
		ProMessageDisplay(MsgFile, (char*)"NotSolid"); // 报错
		return;
	}

	try
	{
		//ProMessageDisplay(MsgFile, (char*)"Test %0s", "ex");
		// 计算长、宽、高（假设outline是已获取的实体轮廓点数组）
		double length = abs(outline[1][0] - outline[0][0]);
		double width = abs(outline[1][1] - outline[0][1]);
		double height = abs(outline[1][2] - outline[0][2]);


		string str1 = to_string(length); 
		string str2 = to_string(width);
		string str3 = to_string(height);
		// 调用ProMessageDisplay，关联消息文件、键名和格式参数
		ProMessageDisplay(MsgFile, (char*)"SolidSize %0s %1s %2s", str1.c_str(), str2.c_str(), str3.c_str());
		// str1[1] = 'a';
		ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", Pra::WCharArrToUtf8String(mdl_Data.name), Pra::WCharArrToUtf8String(mdl_Data.type));

		int window_ID = 0;
		ProWindowCurrentGet(&window_ID);
		ProWindowActivate(window_ID);
	}
	catch (exception ex)
	{
	}
}