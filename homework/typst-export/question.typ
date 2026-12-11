#let question(number, stem, body: none, stacked: false, ..choices) = block(
  width: 100%,
  breakable: false,
  above: 1.5em,
  below: 1.5em,
)[
  #set par(first-line-indent: 0pt, justify: false)
  #let options = choices.pos()
  #strong[#number.] #stem#if options.len() > 0 [（　　）]
  #if body != none { body }
  #if options.len() == 0 {
    v(1em)
    line(length: 100%, stroke: 0.4pt)
  } else {
    layout(size => {
      let pairs = options.enumerate().map(((i, choice)) => (
        numbering("A.", i + 1),
        choice,
      ))
      let columns = 1
      let gap = 1em
      if not stacked and options.len() == 4 {
        let cells = pairs.map(((label, choice)) => [#label #choice])
        let widest = cells.map(it => measure(box(it)).width).fold(0pt, calc.max)
        let gap-width = measure(box(h(gap))).width
        let fits(columns) = columns * widest + (columns - 1) * gap-width <= size.width
        columns = if fits(4) { 4 } else if fits(2) { 2 } else { 1 }
        if columns > 1 {
          return grid(
            columns: (1fr,) * columns,
            column-gutter: gap,
            row-gutter: 0.75em,
            ..cells,
          )
        }
      }
      grid(
        columns: (auto, 1fr),
        column-gutter: 0.5em,
        row-gutter: 0.75em,
        ..pairs.flatten(),
      )
    })
  }
]
