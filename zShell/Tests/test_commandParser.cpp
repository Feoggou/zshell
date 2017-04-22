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
#include "zShell/CreateCommand.h"
#include "zShell/ConcreteCommandParser.h"
#include "zShell/ConcreteCommandInterface.h"

#include "gmock/gmock.h"

#include <memory>

using ::testing::Return;
using ::testing::SetArgReferee;
using ::testing::DoAll;
using ::testing::_;


#define ASSERT_CMD_EQ(cmd, cmdName, cmdArgs) { \
    ASSERT_NE(cmd, nullptr); ASSERT_EQ(cmdName, cmd->name()); ASSERT_EQ(cmdArgs, cmd->arguments()); \
}

Zen::CommandParserImpl createParser(const std::string& msg,
                                    std::shared_ptr<Zen::CommandInterface> cif = std::make_shared<Zen::ConcreteCommandInterface>())
{
    Zen::CommandParserImpl parser {cif};
    parser.setScriptContent(msg);

    return parser;
}

/***************************/

TEST(CommandParser, echoMessage_createsCommandEcho)
{
    auto parser = createParser("echo message");

    Zen::Command* cmd = parser.readNext();

    cmd->arguments();

    ASSERT_CMD_EQ(cmd, "echo", "message");
}

TEST(CommandParser, echoMessageWithNewline_createsCommandEchoWithoutNewline)
{
    auto parser = createParser("echo message\n");

    Zen::Command* cmd = parser.readNext();

    ASSERT_CMD_EQ(cmd, "echo", "message");
}

TEST(CommandParser, exit466_createsCommandExit)
{
    auto parser = createParser("exit 466\n");

    Zen::Command* cmd = parser.readNext();

    ASSERT_CMD_EQ(cmd, "exit", "466");
}

TEST(CommandParser, exit_createsCommandExit_withEmptyArgs)
{
    auto parser = createParser("exit");

    Zen::Command* cmd = parser.readNext();

    ASSERT_CMD_EQ(cmd, "exit", "");
}

TEST(CommandParser, canParseTwoCommands_eachOnItsLine)
{
    auto parser = createParser("echo exiting\nexit\n");

    Zen::Command* cmdEcho = parser.readNext();
    Zen::Command* cmdExit = parser.readNext();
    Zen::Command* cmdNull = parser.readNext();

    ASSERT_CMD_EQ(cmdEcho, "echo", "exiting");
    ASSERT_CMD_EQ(cmdExit, "exit", "");

    ASSERT_EQ(nullptr, cmdNull);
}

TEST(CommandParser, fs_create_createsCommand_FSCreate)
{
    auto parser = createParser("fs@create myfile");

    Zen::Command* cmd = parser.readNext();

    ASSERT_CMD_EQ(cmd, "fs@create", "myfile");
}

/**************************************************/

class MockCommandInterface: public Zen::CommandInterface
{
public:
    MOCK_CONST_METHOD1(readCommandName, std::string(const std::string& line));
    MOCK_CONST_METHOD2(readCommandArgs, std::string(const std::string&, std::string));
    MOCK_CONST_METHOD1(getCommandFile, std::string(const std::string& fileName));
    MOCK_CONST_METHOD1(getCommandInterface, Zen::Command*(const std::string&));
};


TEST(CommandParser, whenHaveCommandCreate_readNext_findsCommandInterface)
{
    //a command in the like of "create file" seeks "cif" file and looks up "create"
    auto cif = std::make_shared<MockCommandInterface>();
    auto parser = createParser("fs@create myfile", cif);

    Zen::CreateCommand cmd;

    EXPECT_CALL(*cif, readCommandName("fs@create myfile"))
            .WillOnce(Return("fs@create"));

    EXPECT_CALL(*cif, getCommandFile("fs@create"))
            .WillOnce(Return("content"));

    EXPECT_CALL(*cif, getCommandInterface("content"))
            .WillOnce(Return(&cmd));

    EXPECT_CALL(*cif, readCommandArgs("fs@create", "fs@create myfile"))
            .WillOnce(Return("myfile"));

    Zen::Command* actual = parser.readNext();

    ASSERT_EQ(&cmd, actual);
}


int main(int argc, char* argv[])
{
        ::testing::InitGoogleMock(&argc, argv);

        return RUN_ALL_TESTS();
}
