/**
 * @file      FrameworkLoopReactor.ixx
 * @brief     循环命令反应器
 * @author    IYATT-yx
 * @copyright Copyright (c) 2026 IYATT-yx.
 *            Licensed under the MIT License. See LICENSE file in the project root for full license information.
 */
module;
#include "StdAfx.h"

export module FrameworkLoopReactor;
import std;
import FrameworkCommands;

export struct CmdLoopOptions
{
	std::vector<AcString> targetCmds;   // 目标命令别名列表，第一项作为默认执行命令
	AcString executeCmdOverride;        // 可选：显式指定每次循环执行的命令名
	AcString exitMessage;               // 取消退出时的提示文案（可为空）
	AcString hostCommandName;           // 退出后用于刷新/恢复的宿主命令名（可为空）
};

export class FrameworkLoopReactor : public AcEditorReactor
{
public:
	FrameworkLoopReactor(AcApDocument* pDoc, CmdLoopOptions options);
	~FrameworkLoopReactor() override;

	FrameworkLoopReactor(const FrameworkLoopReactor&) = delete;
	FrameworkLoopReactor& operator=(const FrameworkLoopReactor&) = delete;

	void start();
	void stop();

	void commandEnded(const ACHAR* cmdStr) override;
	void commandCancelled(const ACHAR* cmdStr) override;
	void commandFailed(const ACHAR* cmdStr) override;

	static void setRefreshLastCmdOnce(const AcString& hostCmd, bool refreshFlag);
	static bool consumeRefreshLastCmdOnce(const AcString& hostCmd);

private:
	const ACHAR* getCommandToExecute() const;
	bool isTargetCmd(const ACHAR* cmdStr) const;

	static std::wstring toUpperWString(const ACHAR* str);
	static std::unordered_set<std::wstring>& getPendingRefreshSet();

	AcApDocument* docPtr = nullptr;
	CmdLoopOptions opts;
	bool attached = false;
	bool running = false;
};