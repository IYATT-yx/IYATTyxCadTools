/**
 * @file      UtilDimOrdLoopReactor.ixx
 * @brief     DIMORD 循环执行器
 * @author    IYATT-yx
 * @copyright Copyright (c) 2026 IYATT-yx.
 *            Licensed under the MIT License. See LICENSE file in the project root for full license information.
 */
module;
#include "StdAfx.h"

export module UtilDimOrdLoopReactor;
import FrameworkCommands;
import FrameworkTranslator;

export class DimOrdLoopReactor : public AcEditorReactor
{
public:
	const FrameworkCommands::CommandList pszCmdList = { L"DIMORDINATE" };

public:
	DimOrdLoopReactor(AcApDocument* pDoc, const AcString& hostCmdName): docPtr(pDoc), hostCommandName(hostCmdName)
	{
		if (acedEditor)
		{
			acedEditor->addReactor(this);
			attached = true;
		}
	}

	~DimOrdLoopReactor() override
	{
		stop();
	}

	void start()
	{
		if (!docPtr)
		{
			return;
		}
		running = true;
		
		FrameworkCommands::executeCommand(this->pszCmdList);
	}

	void stop()
	{
		running = false;
		if (attached && acedEditor)
		{
			acedEditor->removeReactor(this);
			attached = false;
		}
	}

	void commandEnded(const ACHAR* cmdStr) override
	{
		if (!running || !docPtr || !cmdStr)
		{
			return;
		}

		if (isTargetDimOrdCmd(cmdStr))
		{
			FrameworkCommands::executeCommand(this->pszCmdList);
		}
	}

	void commandCancelled(const ACHAR* cmdStr) override
	{
		if (!running || !cmdStr)
		{
			return;
		}

		if (isTargetDimOrdCmd(cmdStr))
		{
			acutPrintf(_(L"\n已退出连续坐标标注。"));
			stop();

			if (docPtr && !hostCommandName.isEmpty())
			{
				setRefreshLastCmdOnce(true);
				AcString refreshCmd;
				const FrameworkCommands::CommandList pszLastCmdList = { hostCommandName.constPtr() };
				FrameworkCommands::executeCommand(pszLastCmdList);
			}
		}
	}

	void commandFailed(const ACHAR* cmdStr) override
	{
		if (!running || !cmdStr)
		{
			return;
		}

		if (isTargetDimOrdCmd(cmdStr))
		{
			stop();
		}
	}

	static void setRefreshLastCmdOnce(bool refreshFlag)
	{
		refreshLastCmdOnce = refreshFlag;
	}
	static bool consumeRefreshLastCmdOnce()
	{
		bool shouldSkip = refreshLastCmdOnce;
		refreshLastCmdOnce = false;
		return shouldSkip;
	}

private:
	static bool isTargetDimOrdCmd(const ACHAR* cmdStr)
	{
		return _wcsicmp(cmdStr, L"DIMORDINATE") == 0
			|| _wcsicmp(cmdStr, L"_DIMORDINATE") == 0
			|| _wcsicmp(cmdStr, L"DIMORD") == 0
			|| _wcsicmp(cmdStr, L"_DIMORD") == 0;
	}

	AcApDocument* docPtr = nullptr;
	AcString hostCommandName;
	bool attached = false;
	bool running = false;
	inline static bool refreshLastCmdOnce = false;
};