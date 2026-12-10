"""Run from any directory: python3 tests/check.py (requires a C11 compiler)."""

import os
import re
import shlex
import subprocess
import tempfile
from pathlib import Path
from xml.etree import ElementTree

ROOT = Path(__file__).resolve().parents[1]
CODE = re.compile(r"^```c[ \t]*\n(.*?)^```[ \t]*$", re.MULTILINE | re.DOTALL)
IMAGE = re.compile(r"!\[[^\]]*\]\(([^)]+)\)")


def check_images(article, markdown):
    images = IMAGE.findall(markdown)
    for name in images:
        image = (article.parent / name).resolve(strict=True)
        if not image.is_relative_to(article.parent) or not image.is_file():
            raise ValueError(f"{article}: 发布目录外的图片：{name}")
        if image.suffix == ".svg":
            if ElementTree.parse(image).getroot().tag != "{http://www.w3.org/2000/svg}svg":
                raise ValueError(f"{image}: 不是 SVG 图片")

    return images


def check(article, work):
    markdown = article.read_text(encoding="utf-8")
    images = check_images(article, markdown)

    blocks = CODE.findall(markdown)
    if blocks:
        chapter = article.parent.name
        test = (ROOT / "tests" / f"{chapter}.c").read_text(encoding="utf-8")
        source = work / f"{chapter}.c"
        source.write_text("\n".join([*blocks, test]), encoding="utf-8")
        binary = work / chapter
        subprocess.run([*shlex.split(os.environ.get("CC", "cc")), "-std=c11", "-Wall",
                        "-Wextra", "-Wpedantic", "-Werror", str(source), "-o", str(binary)],
                       check=True)
        subprocess.run([binary], check=True, timeout=10)
    print(f"通过：{article.stem}（{len(blocks)} 个 C 片段，{len(images)} 处配图）")


if __name__ == "__main__":
    articles = sorted((ROOT / "notes").glob("*/*.md"))
    if not articles:
        raise SystemExit("没有找到章节")
    with tempfile.TemporaryDirectory() as temp:
        for article in articles:
            check(article, Path(temp))
