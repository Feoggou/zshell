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

#include "zShell/zShell.h"

#include "zShell/Command.h"
#include "zShell/ConcreteCommandParser.h"

#include "gmock/gmock.h"

using ::testing::Return;
using ::testing::SetArgReferee;
using ::testing::DoAll;
using ::testing::_;

//TODO: refactor

class MockShell: public Zen::Shell
{
public:
    MOCK_METHOD1(readFile, std::string(const std::string& fileName));
    MOCK_METHOD2(execute, int(const std::string&, std::string&));
    MOCK_METHOD1(outputToStdout, void(const std::string&));
};


class MockParser: public Zen::CommandParser
{
public:
    void setScriptContent(const std::string&) override {}

    MOCK_METHOD0(readNext, Zen::Command*());
};


class MockCommand: public Zen::Command
{
public:
    MockCommand(const std::string& args) {}
    std::string arguments() const override { return ""; }
    void setArguments(const std::string&) override { }
    std::string name() const override { return ""; }

    MOCK_METHOD1(execute, int(std::string&));
};

class ZShellTest: public ::testing::Test
{
protected:
    MockParser parser;
    Zen::ZShell shell { parser };
    std::string stdOutContent;
};

/*******************************************/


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


TEST_F(ZShellTest, readFile)
{
    std::string actual = shell.readFile("echo.zsh");

    ASSERT_EQ("echo mymessage\n\n", actual);
}

TEST_F(ZShellTest, whenScriptDoesNotExist_readFile_throwsException)
{
    ASSERT_THROW(shell.readFile("<file not existing >"), std::exception);
}

TEST_F(ZShellTest, executeEcho_callsParser_executesCommandEcho)
{
    MockCommand echoCmd {"message"};

    EXPECT_CALL(parser, readNext())
            .WillOnce(Return(&echoCmd))
            .WillOnce(Return(nullptr));

    //TODO: should we also expect 'setScriptContent' to be called?
    EXPECT_CALL(echoCmd, execute(_));

    shell.execute("echo message", stdOutContent);
}

TEST_F(ZShellTest, when_haveTwoCommands_callReadNextCommand_thenExecuteEach)
{
    MockCommand echoCmd{"exiting..."}, exitCmd{"-5"};

    EXPECT_CALL(parser, readNext())
            .WillOnce(Return(&echoCmd))
            .WillOnce(Return(&exitCmd))
            .WillOnce(Return(nullptr));

    //TODO: should we also expect 'setScriptContent' to be called?
    EXPECT_CALL(echoCmd, execute(_));
    EXPECT_CALL(exitCmd, execute(_));

    shell.execute("<dummy>", stdOutContent);
}

TEST_F(ZShellTest, when_firstCommandFails_othersAreNotExecuted)
{
    MockCommand failingCmd{"##??<error>"};

    EXPECT_CALL(parser, readNext())
            .Times(1)
            .WillOnce(Return(&failingCmd));

    //TODO: should we also expect 'setScriptContent' to be called?
    EXPECT_CALL(failingCmd, execute(_))
            .WillOnce(Return(-4));

    int result = shell.execute("<dummy>", stdOutContent);

    ASSERT_EQ(-4, result);
}


int main(int argc, char* argv[])
{
        ::testing::InitGoogleMock(&argc, argv);

        return RUN_ALL_TESTS();
}
