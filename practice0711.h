// 下列 ifdef 块是创建使从 DLL 导出更简单的
// 宏的标准方法。此 DLL 中的所有文件都是用命令行上定义的 PRACTICE0711_EXPORTS
// 符号编译的。在使用此 DLL 的
// 任何项目上不应定义此符号。这样，源文件中包含此文件的任何其他项目都会将
// PRACTICE0711_API 函数视为是从 DLL 导入的，而此 DLL 则将用此宏定义的
// 符号视为是被导出的。
#ifdef PRACTICE0711_EXPORTS
#define PRACTICE0711_API __declspec(dllexport)
#else
#define PRACTICE0711_API __declspec(dllimport)
#endif

#include "main.h"


class Pra {
public:

	ProSolid assembly;

	ProError ShowSimpleOKDialog(ProUIMessageType messageType, const wchar_t* dialogTitle, const wchar_t* Message);

	static std::string WCharArrToUtf8String(const wchar_t* wchar_arr);
	static std::string WCharToWinString(const wchar_t* wchar_arr);
};
