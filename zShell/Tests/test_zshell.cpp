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

#include "zLib/TextFile.h"

#include "gmock/gmock.h"

using ::testing::Return;
using ::testing::SetArgReferee;
using ::testing::DoAll;
using ::testing::_;

//TODO: refactor

class MockShell: public Zen::Shell
{
public:
    explicit MockShell(std::shared_ptr<Zen::TextFile> textFile)
        : Shell(textFile)
    {}

    MOCK_METHOD2(execute, int(const std::string&, std::string&));
    MOCK_CONST_METHOD1(outputToStdout, void(const std::string&));
};

class MockTextFile: public Zen::TextFile
{
public:
    MOCK_METHOD1(readAll, std::string(const std::string& fileName));
};

class MockParser: public Zen::CommandParser
{
public:
    void setScriptContent(const std::string&) override {}

    // TODO: update google test to 1.8 and follow this documenatation:
    //      https://github.com/google/googletest/blob/master/googlemock/docs/CookBook.md
    // in google test 1.8, we can do without this Proxy hack
    MOCK_METHOD0(readNextProxy, Zen::Command*());

    std::unique_ptr<Zen::Command> readNext() override
    {
        return std::unique_ptr<Zen::Command> { readNextProxy() };
    }
};


class MockCommand: public Zen::Command
{
public:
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
    auto textFile = std::make_shared<MockTextFile>();
    MockShell shell(textFile);

    EXPECT_CALL(*textFile, readAll("filename"))
            .WillOnce(Return(std::string("scriptcontent")));

    EXPECT_CALL(shell, execute("scriptcontent", _))
            .WillOnce(DoAll(SetArgReferee<1>("message"), Return(0)));

    EXPECT_CALL(shell, outputToStdout("message"));

    shell.runScript("filename");
}

TEST_F(ZShellTest, executeEcho_callsParser_executesCommandEcho)
{
    auto echoCmd = new MockCommand;
    echoCmd->setArguments("message");

    // TODO: update google test to 1.8 and follow this documenatation:
    //      https://github.com/google/googletest/blob/master/googlemock/docs/CookBook.md
    // In order to learn how to use Return(MyMove(...
    EXPECT_CALL(parser, readNextProxy())    //TODO: readNext()
            .WillOnce(Return(echoCmd))
            .WillOnce(Return(nullptr));

    //TODO: should we also expect 'setScriptContent' to be called?
    EXPECT_CALL(*echoCmd, execute(_));

    shell.execute("echo message", stdOutContent);
}

TEST_F(ZShellTest, when_haveTwoCommands_callReadNextCommand_thenExecuteEach)
{
    //MockCommand echoCmd, exitCmd;
    auto echoCmd = new MockCommand;
    auto exitCmd = new MockCommand;

    echoCmd->setArguments("exiting...");
    exitCmd->setArguments("-5");

    // TODO: update google test to 1.8 and follow this documenatation:
    //      https://github.com/google/googletest/blob/master/googlemock/docs/CookBook.md
    // In order to learn how to use Return(MyMove(...
    EXPECT_CALL(parser, readNextProxy())    //TODO: readNext()
            .WillOnce(Return(echoCmd))
            .WillOnce(Return(exitCmd))
            .WillOnce(Return(nullptr));

    //TODO: should we also expect 'setScriptContent' to be called?
    EXPECT_CALL(*echoCmd, execute(_));
    EXPECT_CALL(*exitCmd, execute(_));

    shell.execute("<dummy>", stdOutContent);
}

TEST_F(ZShellTest, when_firstCommandFails_othersAreNotExecuted)
{
    auto failingCmd = new MockCommand;

    failingCmd->setArguments("##??<error>");

    // TODO: update google test to 1.8 and follow this documenatation:
    //      https://github.com/google/googletest/blob/master/googlemock/docs/CookBook.md
    // In order to learn how to use Return(MyMove(...
    EXPECT_CALL(parser, readNextProxy())    //TODO: readNext()
            .Times(1)
            .WillOnce(Return(failingCmd));

    //TODO: should we also expect 'setScriptContent' to be called?
    EXPECT_CALL(*failingCmd, execute(_))
            .WillOnce(Return(-4));

    int result = shell.execute("<dummy>", stdOutContent);

    ASSERT_EQ(-4, result);
}

int main(int argc, char* argv[])
{
        ::testing::InitGoogleMock(&argc, argv);

        return RUN_ALL_TESTS();
}
