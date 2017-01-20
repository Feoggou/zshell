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

#include "zLib/zLib.h"

namespace Zen
{
    class IShell
    {
    public:
        virtual ~IShell() {}

        virtual std::string readFile(const std::string& fileName) = 0;
        virtual std::string execute(const std::string& scriptContent) = 0;
        virtual void outputToStdout(const std::string& message) = 0;

        void runScript(const std::string& scriptFile);
    };

    /* class ZShell
     * Responsibity: performs the execution of a script given a script file.
     *               In the future, possibly: also of a line of input from terminal (interactive).
    */
    class ZShell final: public IShell
	{
    public:
        ZShell() = default;

        std::string readFile(const std::string& fileName) override;
        std::string execute(const std::string& scriptContent) override;
        void outputToStdout(const std::string& message) override;
	};
}
