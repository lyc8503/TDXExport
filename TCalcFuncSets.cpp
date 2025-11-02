#include "stdafx.h"
#include "TCalcFuncSets.h"
#include <debugapi.h>
#include <stdio.h>


void __cdecl OutputDebugStringF(const char* format, ...)
{
	va_list vlArgs;
	char* strBuffer = (char*)GlobalAlloc(GPTR, 4096);

	va_start(vlArgs, format);
	_vsnprintf(strBuffer, 4096 - 1, format, vlArgs);
	va_end(vlArgs);
	strcat(strBuffer, "\n");
	OutputDebugStringA(strBuffer);
	GlobalFree(strBuffer);
	return;
}

void* g_funGetVarName;


void TDX_GetStringValue(int i, char* pBuf){
	((void (WINAPI*)(char*, int))g_funGetVarName)(pBuf, i);
}


void TestPlugin1(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
	OutputDebugString("Hello world from TDXDLL func1");

	char szParamBuf[512] = { 0 };
	// WTF, 但网上是这么说的
	TDX_GetStringValue((DWORD)(pfINa[0] + 0.49), szParamBuf);
	OutputDebugStringF("LEN: %d, first string parameter A recved: %s", DataLen, szParamBuf);
}

#define LINE_SIZE 10

float DataBuf[25600][LINE_SIZE];
int BufLen;

void SaveBuf(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
	OutputDebugString("[TDX] Call final save");
	// 约定
	// Param A: 股票代码（最终写出的文件名）

	char szParamABuf[512] = { 0 };

	TDX_GetStringValue((DWORD)(pfINa[0]), szParamABuf);
	OutputDebugStringF("CODE: %s, BufLen: %d, DataLen: %d", szParamABuf, BufLen, DataLen);
	if (DataLen != BufLen) {
		OutputDebugString("WTF, data len != buf len, return early");
		return;
	}

	FILE f;
	char szFileName[512] = { 0 };
	sprintf(szFileName, "d:\\tdx_export\\%s.txt", szParamABuf);
	FILE* file = fopen(szFileName, "w");

	for (int i = 0; i < DataLen; i++) {
		for (int j = 0; j < LINE_SIZE; j++) {
			if (j == LINE_SIZE - 1) {
				fprintf(file, "%f\n", DataBuf[i][j]);
			}
			else {
				fprintf(file, "%f,", DataBuf[i][j]);
			}
		}
	}

	fclose(file);
}


void LoadBuf(int DataLen, int Index, float* pfINa, float* pfINb, float* pfINc)
{
	OutputDebugStringF("[TDX] Call load buf with len: %d", DataLen);
	BufLen = DataLen;
	for (int line = 0; line < BufLen; line++) {
		DataBuf[line][Index * 3] = pfINa[line];
		DataBuf[line][Index * 3 + 1] = pfINb[line];
		DataBuf[line][Index * 3 + 2] = pfINc[line];
	}
}


void LoadBuf1(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
	LoadBuf(DataLen, 0, pfINa, pfINb, pfINc);
}


void LoadBuf2(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
	LoadBuf(DataLen, 1, pfINa, pfINb, pfINc);
}

void LoadBuf3(int DataLen, float* pfOUT, float* pfINa, float* pfINb, float* pfINc)
{
	LoadBuf(DataLen, 2, pfINa, pfINb, pfINc);
}

// 加载的函数
PluginTCalcFuncInfo g_CalcFuncSets[] = 
{
	{9,(pPluginFUNC)&TestPlugin1},
	{8,(pPluginFUNC)&SaveBuf},
	{1,(pPluginFUNC)&LoadBuf1},
	{2,(pPluginFUNC)&LoadBuf2},
	{3,(pPluginFUNC)&LoadBuf3},

	{0,NULL},
};

// 导出给TCalc的注册函数
BOOL RegisterTdxFunc(PluginTCalcFuncInfo** pFun)
{
	if(*pFun==NULL)
	{
		(*pFun)=g_CalcFuncSets;

		OutputDebugString("on TDXDLL register");

		char szFullPath[] = "D:\\zd_huatai\\TCalc.dll";
		HANDLE h = LoadLibrary(szFullPath);
		g_funGetVarName = GetProcAddress((HMODULE)h, "?GetCharFromPos@CMainCalcInterface@@QAEHPADJ@Z");
		OutputDebugStringF("TDX GetCharFromPos loc: %d", g_funGetVarName);

		return TRUE;
	}
	return FALSE;
}
