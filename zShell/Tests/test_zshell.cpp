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

#include "gmock/gmock.h"
#include "zShell/zShell.h"

using ::testing::Return;
using ::testing::SetArgReferee;
using ::testing::DoAll;
using ::testing::_;


class MockShell: public Zen::Shell
{
public:
    MOCK_METHOD1(readFile, std::string(const std::string& fileName));
    MOCK_METHOD2(execute, int(const std::string&, std::string&));
    MOCK_METHOD1(outputToStdout, void(const std::string&));
};


TEST(ZShell, givenFileName_readsAndExecutesScript)
{
    MockShell shell;

    EXPECT_CALL(shell, readFile("filename"))
            .WillOnce(Return(std::string("scriptcontent")));

    EXPECT_CALL(shell, execute("scriptcontent", _))
            .WillOnce(DoAll(SetArgReferee<1>("message"), Return(0)));

    EXPECT_CALL(shell, outputToStdout("message"));

    shell.runScript("filename");
}


TEST(ZShell, readFile)
{
    Zen::ZShell shell;

    std::string actual = shell.readFile("echo.zsh");

    ASSERT_EQ("echo mymessage", actual);
}

TEST(ZShell, whenScriptDoesNotExist_readFile_throwsException)
{
    Zen::ZShell shell;

    ASSERT_THROW(shell.readFile("<file not existing >"), std::exception);
}

TEST(ZShell, executeEcho_printsMessageToStdout)
{
    Zen::ZShell shell;
    std::string actual;

    shell.execute("echo message", actual);

    ASSERT_EQ("message", actual);
}

TEST(ZShell, executeExit34_returns34)
{
    Zen::ZShell shell;
    std::string stdOutContent;

    int exitCode = shell.execute("exit 34", stdOutContent);

    ASSERT_EQ(34, exitCode);
}


int main(int argc, char* argv[])
{
        ::testing::InitGoogleMock(&argc, argv);

        return RUN_ALL_TESTS();
}
