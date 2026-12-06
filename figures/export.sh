#!/bin/sh
# Each standalone TikZ picture is one tightly cropped PDF page.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
pdflatex -halt-on-error -interaction=nonstopmode -output-directory="$work" chapters.tex
page=0
for image in 01-overview/representations 01-overview/recursion \
             02-linear-list/array-insert 02-linear-list/rings 02-linear-list/reorder \
             02-linear-list/stable-partition 03-stack-queue/shared-stack \
             03-stack-queue/ring-queue; do
    page=$((page + 1))
    pdftocairo -svg -f "$page" -l "$page" "$work/chapters.pdf" "$work/image.svg"
    mv "$work/image.svg" "../notes/${image%/*}/images/${image#*/}.svg"
done
