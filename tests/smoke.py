"""Launch the real CLI with synthetic input; never read existing score files."""
from pathlib import Path
import subprocess
import sys
import tempfile

binary = str(Path(sys.argv[1]).resolve())

def run(sequence, markers):
    with tempfile.TemporaryDirectory() as directory:
        result = subprocess.run(
            [binary], input=sequence, text=True, capture_output=True,
            cwd=directory, timeout=35, check=True,
        )
        for marker in markers:
            assert marker in result.stdout, (marker, result.stdout[-500:])
        assert not Path(directory, "topScorers.txt").exists()

run("Demo\n5\n", ["CANDY CRUSH", "MAIN MENU"])
run("Demo\n2\n\n3\n\n5\n", ["CREDITS", "INSTRUCTIONS", "MAIN MENU"])
run("Demo\n1\ninvalid\n5\n", ["Please enter 1 or 2."])
run("Demo\n1\n1\n0\n1\n1\n1\n", ["Target: 70", "Only adjacent in-bounds candies"])
run("Demo\n1\n2\n11\n1\n1\n1\n", ["Target: 125", "Only adjacent in-bounds candies"])
print("CLI smoke tests passed.")
