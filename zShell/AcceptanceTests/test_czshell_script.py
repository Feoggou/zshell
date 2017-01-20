import unittest
import subprocess
import os


EXE = "./cZShell"


class TestCZShell(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        os.chdir("./bin")
        print ("changed dir to bin")


    def test_echo(self):

        completed_proc = subprocess.run([EXE, "-s", "echo.zsh"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        actual = completed_proc.stdout.decode("utf-8")
        errors = completed_proc.stderr.decode("utf-8")

        self.assertIs("", errors)
        self.assertEqual("mymessage\n", actual)

    def test_echoOtherMessage(self):
        completed_proc = subprocess.run([EXE, "-s", "echo_other.zsh"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        actual = completed_proc.stdout.decode("utf-8")
        errors = completed_proc.stderr.decode("utf-8")

        self.assertIs("", errors)
        self.assertEqual("other-message\n", actual)


if __name__ == '__main__':
    unittest.main()
