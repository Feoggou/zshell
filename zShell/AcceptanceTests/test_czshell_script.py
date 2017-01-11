import unittest
import subprocess


EXE = "./bin/cZShell"


class TestCZShell(unittest.TestCase):
    def test_print(self):

        completed_proc = subprocess.run([EXE, "-s", "print.zsh"], stdout=subprocess.PIPE)
        actual = completed_proc.stdout.decode("utf-8")

        self.assertEqual("mymessage\n", actual)

    def test_printOtherMessage(self):
        completed_proc = subprocess.run([EXE, "-s", "print_other.zsh"], stdout=subprocess.PIPE)
        actual = completed_proc.stdout.decode("utf-8")

        self.assertEqual("other-message\n", actual)


if __name__ == '__main__':
    unittest.main()
