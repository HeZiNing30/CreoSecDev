#ifdef PRACTICE0711_EXPORTS
#define PRACTICE0711_API __declspec(dllexport)
#else
#define PRACTICE0711_API __declspec(dllimport)
#endif
#include "main.h"

#include <ProSolid.h>
#include <ProToolkit.h>
#include <ProUtil.h>
#include <ProMdl.h>
#include <cmath>
#include <ProMessage.h>
#include <cstdio>
#include <iostream>
#include <string>

class SelfCountSolidSize{
public:

	void ShowProMdlCurrnetGet();
};