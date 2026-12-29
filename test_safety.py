import itertools
import pathlib
import subprocess
import unittest


def explain(data, status):
    run = subprocess.run(["./banker", "--explain"], input=data, text=True,
                         capture_output=True, timeout=3)
    assert run.returncode == status, (data, run.stdout, run.stderr)
    return run.stderr if status == 2 else run.stdout


class SafetyTests(unittest.TestCase):
    def test_revisit(self):
        trace = explain(pathlib.Path("safe.txt").read_text(), 0)
        self.assertIn("SAFE | completion order: P1 P0", trace)
        self.assertIn("work [1 0] + release [1 0] -> [2 0]", trace)

    def test_stalled_after_release(self):
        trace = explain(pathlib.Path("blocked.txt").read_text(), 1)
        self.assertIn("UNSAFE | completion order: P2\nP0 short: R1=1\nP1 short: R0=1", trace)

    def test_invalid(self):
        for data in ("", "0 2", "257 1", "1 1 -1 0 0", "1 1 0 1 0",
                     "1 1 0 1", "1 1 0 1 1 extra"):
            self.assertIn("Invalid scenario", explain(data, 2))

    def test_large_release(self):
        self.assertIn("-> [4294967294]", explain("1 1 2147483647 2147483647 2147483647", 0))

    def test_two_jobs_against_all_orders(self):
        for free, a, b, x, y in itertools.product(range(2), repeat=5):
            jobs = [(a, x), (b, y)]
            safe = any(first[1] <= free and second[1] <= free + first[0]
                       for first, second in itertools.permutations(jobs))
            explain(f"2 1 {free} {a} {a+x} {b} {b+y}", 0 if safe else 1)


if __name__ == "__main__":
    unittest.main()
