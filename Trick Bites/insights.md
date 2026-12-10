# Insights (no-code learnings)

Things I learned that don't have a code snippet: theorems, observations, 
"when to think X", proof ideas.
One entry per idea. Keep each short enough to skim mid-contest.

## Entry format

### <Name>
- **Idea:** one or two sentences, the core statement
- **Use when:** how to recognize a problem that needs it
- **Why it helps:** what it turns the problem into
- **Watch out:** pitfalls, conditions that must hold
- **Seen in:** problem links / names (optional)

---

## Hall's theorem

- **Idea:** a bipartite graph has a matching saturating the left side
    iff every subset S of the left side has |N(S)| >= |S|.
- **Use when:** "assign each X to a distinct Y from its allowed set",
    especially when the graph is too big or implicit to run flow or Kuhn on.
- **Why it helps:** turns "build a matching" into "check a condition",
    and for structured graphs the condition becomes cheap:
- **Intervals:** only contiguous ranges matter.
    Check for every a <= b that #{i : a <= l_i and r_i <= b} <= b - a + 1.
    This is also why "sort by deadline + priority queue" greedy works.
- **Small left side (<= ~20):** loop over masks, compute the union of neighborhoods,
    check popcount(mask) <= |N(mask)|. Independent of the right side's size.
- **k-regular bipartite:** always has a perfect matching, so it splits into k perfect matchings
    (edge coloring, "split into k permutations").
- **Deficiency form:** max matching = |L| - max over S of (|S| - |N(S)|).
    Gives how many are left unmatched, and the worst S is the certificate.
- **Watch out:** the condition is over all subsets,
  so it only helps when structure lets you reduce the subsets you need to check.
