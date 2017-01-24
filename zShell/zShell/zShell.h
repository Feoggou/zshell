/*
*  Copyright 2015 Samuel Ghineț
*  
*  Licensed under the Apache License, Version 2.0 (the "License");
*  you may not use this file except in compliance with the License.
*  You may obtain a copy of the License at
*  
*      http://www.apache.org/licenses/LICENSE-2.0
*  
*  Unless required by applicable law or agreed to in writing, software
*  distributed under the License is distributed on an "AS IS" BASIS,
*  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*  See the License for the specific language governing permissions and
*  limitations under the License.
*/

#pragma once

#include "Shell.h"
#include "zLib/zLib.h"

#include "CommandParser.h"


namespace Zen
{
    /* class ZShell
     * Responsibity: performs the execution of a script given a script file.
     *               In the future, possibly: also of a line of input from terminal (interactive).
    */
    class ZShell final: public Shell
	{
    public:
        ZShell(CommandParser& parser);

        std::string readFile(const std::string& fileName) override;
        int execute(const std::string& scriptContent, std::string& stdOutContent) override;
        void outputToStdout(const std::string& message) override;

    private:
        CommandParser& cmdParser;
	};
}
