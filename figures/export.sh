#!/bin/sh
# Assemble chapters.tex from the shared preamble plus every parts/*.tex listed
# in parts-order.txt. Each part is one tightly cropped PDF page. A part whose
# first line is '%out chapter/name' is exported to notes/chapter/images/name.svg;
# '%out problems/lab/name' and '%out homework/set/name' export within their set.
# With arguments, export only the named parts (without the .tex extension).
set -eu
cd "$(dirname "$0")"
if [ "$#" -eq 0 ]; then
    set -- $(cat parts-order.txt)
else
    for part do
        if ! grep -Fxq -- "$part" parts-order.txt; then
            printf 'unknown figure part: %s\n' "$part" >&2
            exit 1
        fi
    done
fi
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
{
    cat preamble.tex
    echo '\begin{document}'
    for part do cat "parts/$part.tex"; done
    echo '\end{document}'
} > "$work/chapters.tex"
pdflatex -halt-on-error -interaction=nonstopmode -output-directory="$work" "$work/chapters.tex" >/dev/null
page=0
for part do
    page=$((page + 1))
    out=$(sed -n 's/^%out //p' "parts/$part.tex" | head -1)
    [ -n "$out" ] || continue
    case "$out" in
        problems/*|homework/*) out="../$out" ;;
        *) out="../notes/$out" ;;
    esac
    pdftocairo -svg -f "$page" -l "$page" "$work/chapters.pdf" "$work/image.svg"
    mkdir -p "${out%/*}/images"
    mv "$work/image.svg" "${out%/*}/images/${out##*/}.svg"
done
echo "exported"
