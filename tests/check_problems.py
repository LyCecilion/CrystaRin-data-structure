"""Compile each lab solution and check its documented I/O: python3 tests/check_problems.py."""

import os
import re
import shlex
import subprocess
import tempfile
from pathlib import Path

from check import ROOT, check_images

HEADING = re.compile(r"^## (0[1-8])\b[^\n]*$", re.MULTILINE)
LABEL = re.compile(r"^\*\*样例(输入|输出)\*\*[ \t]*$", re.MULTILINE)
SAMPLE = re.compile(
    LABEL.pattern + r"\n(?:[ \t]*\n)*^```text[ \t]*\n(.*?)^```[ \t]*$",
    re.MULTILINE | re.DOTALL,
)


def check_lab(lab, work):
    article = lab / "lab.md"
    markdown = article.read_text(encoding="utf-8")
    check_images(article, markdown)
    sections = HEADING.split(markdown)[1:]
    numbers = [f"{number:02}" for number in range(1, 9)]
    if sections[::2] != numbers:
        raise ValueError(f"{article}: 应按顺序列出第 01–08 题")
    sources = sorted(lab.glob("*.c"))
    if [source.name.split("-", 1)[0] for source in sources] != numbers:
        raise ValueError(f"{lab}: 每题应有且仅有一个独立 C 源文件")

    compiler = shlex.split(os.environ.get("CC", "cc"))
    passed = 0
    for source, section in zip(sources, sections[1::2], strict=True):
        labels = LABEL.findall(section)
        samples = SAMPLE.findall(section)
        if not labels or labels != [kind for kind, _ in samples] or labels != [
            "输入", "输出"
        ] * (len(labels) // 2):
            raise ValueError(f"{source}: 样例应使用成对的输入和输出 text 代码块")
        binary = work / source.stem
        subprocess.run(
            [*compiler, "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
             str(source), "-o", str(binary)],
            check=True,
        )
        for index in range(0, len(samples), 2):
            stdin = samples[index][1]
            expected = samples[index + 1][1]
            result = subprocess.run(
                [binary], input=stdin, encoding="utf-8", capture_output=True,
                check=True, timeout=3,
            )
            if result.stdout != expected or result.stderr:
                raise ValueError(
                    f"{source}: 样例 {index // 2 + 1}\n"
                    f"预期输出：{expected!r}\n实际输出：{result.stdout!r}\n"
                    f"标准错误：{result.stderr!r}"
                )
            passed += 1
    print(f"通过：上机 {lab.name}（{len(sources)} 个 C 程序，{passed} 组样例）")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        for number in ("01", "02", "03", "04"):
            check_lab(ROOT / "problems" / number, Path(temp))
