/**
 * @file      FrameworkLoopReactor.cpp
 * @brief     循环命令反应器
 * @author    IYATT-yx
 * @copyright Copyright (c) 2026 IYATT-yx.
 *            Licensed under the MIT License. See LICENSE file in the project root for full license information.
 */
module;
#include "StdAfx.h"

module FrameworkLoopReactor;
import FrameworkTranslator;

FrameworkLoopReactor::FrameworkLoopReactor(AcApDocument* pDoc, CmdLoopOptions options)
	: docPtr(pDoc), opts(std::move(options))
{
	if (acedEditor)
	{
		acedEditor->addReactor(this);
		this->attached = true;
	}
}

FrameworkLoopReactor::~FrameworkLoopReactor()
{
	stop();
}

void FrameworkLoopReactor::start()
{
	if (!this->docPtr)
	{
		return;
	}

	const ACHAR* cmdToRun = getCommandToExecute();
	if (!cmdToRun || cmdToRun[0] == L'\0')
	{
		return;
	}

	this->running = true;
	FrameworkCommands::CommandList cmdList = { cmdToRun };
	FrameworkCommands::executeCommand(cmdList, true, this->docPtr);
}

void FrameworkLoopReactor::stop()
{
	this->running = false;
	if (this->attached && acedEditor)
	{
		acedEditor->removeReactor(this);
		this->attached = false;
	}
}

void FrameworkLoopReactor::commandEnded(const ACHAR* cmdStr)
{
	if (!this->running || !this->docPtr || !cmdStr)
	{
		return;
	}

	if (isTargetCmd(cmdStr))
	{
		const ACHAR* cmdToRun = getCommandToExecute();
		if (cmdToRun && cmdToRun[0] != L'\0')
		{
			FrameworkCommands::CommandList cmdList = { cmdToRun };
			FrameworkCommands::executeCommand(cmdList, true, this->docPtr);
		}
	}
}

void FrameworkLoopReactor::commandCancelled(const ACHAR* cmdStr)
{
	if (!this->running || !cmdStr)
	{
		return;
	}

	if (isTargetCmd(cmdStr))
	{
		if (!this->opts.exitMessage.isEmpty())
		{
			acutPrintf(_(this->opts.exitMessage.constPtr()));
		}
		stop();

		if (this->docPtr && !this->opts.hostCommandName.isEmpty())
		{
			setRefreshLastCmdOnce(this->opts.hostCommandName, true);
			FrameworkCommands::CommandList hostCmdList = { this->opts.hostCommandName.constPtr() };
			FrameworkCommands::executeCommand(hostCmdList, true, this->docPtr);
		}
	}
}

void FrameworkLoopReactor::commandFailed(const ACHAR* cmdStr)
{
	if (!this->running || !cmdStr)
	{
		return;
	}

	if (isTargetCmd(cmdStr))
	{
		stop();
	}
}

void FrameworkLoopReactor::setRefreshLastCmdOnce(const AcString& hostCmd, bool refreshFlag)
{
	std::wstring key = toUpperWString(hostCmd.constPtr());
	auto& pendingSet = getPendingRefreshSet();
	if (refreshFlag)
	{
		pendingSet.insert(std::move(key));
	}
	else
	{
		pendingSet.erase(key);
	}
}

bool FrameworkLoopReactor::consumeRefreshLastCmdOnce(const AcString& hostCmd)
{
	std::wstring key = toUpperWString(hostCmd.constPtr());
	auto& pendingSet = getPendingRefreshSet();
	auto it = pendingSet.find(key);
	if (it != pendingSet.end())
	{
		pendingSet.erase(it);
		return true;
	}
	return false;
}

const ACHAR* FrameworkLoopReactor::getCommandToExecute() const
{
	if (!this->opts.executeCmdOverride.isEmpty())
	{
		return this->opts.executeCmdOverride.constPtr();
	}
	if (!this->opts.targetCmds.empty() && !this->opts.targetCmds.front().isEmpty())
	{
		return this->opts.targetCmds.front().constPtr();
	}
	return nullptr;
}

bool FrameworkLoopReactor::isTargetCmd(const ACHAR* cmdStr) const
{
	for (const auto& alias : this->opts.targetCmds)
	{
		if (!alias.isEmpty() && _wcsicmp(cmdStr, alias.constPtr()) == 0)
		{
			return true;
		}
	}
	return false;
}

std::wstring FrameworkLoopReactor::toUpperWString(const ACHAR* str)
{
	if (!str)
	{
		return {};
	}

	std::wstring out(str);
	for (auto& ch : out)
	{
		ch = static_cast<wchar_t>(std::towupper(ch));
	}
	return out;
}

std::unordered_set<std::wstring>& FrameworkLoopReactor::getPendingRefreshSet()
{
	static std::unordered_set<std::wstring> set;
	return set;
}