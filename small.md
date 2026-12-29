# A sharp cutoff for longer paths using three outside vertices

PythonProgrammer77 with Codex, December 2026  
A proposed computer-assisted partial result on [MathOverflow 251558](https://mathoverflow.net/questions/251558)

## Statement

In a finite simple graph let $P$ be a path on positions $0,\ldots,n-1$ in order. Every remaining edge joins a position to an outside vertex, called a hub. All degrees are at least three. A gain uses the same endpoints and has more vertices than $P$. Define $b_k$ to be the smallest $n$ with an example in which no gain uses at most $k$ hubs.

**Theorem.** $b_3=23$ and $27\le b_4\le36$. In particular every configuration through **26 positions** satisfies the original conjecture, with at most four hubs required. We count positions, so these 26 positions specify a path of length 25. There is no upper degree restriction.

The proof is by finite exhaustion with the programs attached. The upper examples still have gains of higher cost. The companion paper *How many outside vertices can a longer path require?* gives infinite families. The general question of existence remains open here.

## 1. Upper examples

For $n=23$, use the following fifteen hub neighborhoods in order.
$$
\begin{array}{rrrr}
(1,3,6)& (2,6,10)&(3,5,10)&(4,10,22)\\
(6,9,22)&(7,18,22)&(6,8,22)&(14,18,21)\\
(14,18,20)&(0,14,19)&(0,15,17)&(0,10,16)\\
(0,11,14)&(0,12,14)&(0,13,22)&
\end{array}
$$
Number hubs consecutively from 23. One gain is
$$
0,1,\ldots,10,34,16,17,18,19,20,21,30,14,35,11,12,13,37,22.
$$

For $n=36$ mark $0,5,\ldots,35$. For each ordinary position $i$ make one hub with neighbors $i$ and the two marks given by row and column in the following table. Each entry gives **indices** of marks, to be multiplied by five. Rows begin at the left mark $5a$, and columns refer to $i=5a+t$.
$$
\begin{array}{c|cccc}
a &t=1&t=2&t=3&t=4\\\hline
0&(2,3)&(2,3)&(0,2)&(0,7)\\
1&(3,4)&(1,4)&(2,3)&(1,4)\\
2&(4,5)&(2,5)&(3,4)&(2,4)\\
3&(5,6)&(3,5)&(3,5)&(3,5)\\
4&(6,7)&(4,6)&(5,6)&(4,6)\\
5&(0,7)&(0,5)&(5,6)&(5,7)\\
6&(0,1)&(0,6)&(6,7)&(0,6)\\
\end{array}
$$

The file **examples.txt** has one graph per line. After the tag and $n$, each integer encodes one hub by the sum of $2^i$ over its neighbors. The program **direct.cpp** enumerates all simple paths from the first position to the last by extending to every unvisited neighbor, stopping at the terminal and forbidding a sixth hub. The smaller Python program **witness.py** gives a second direct check. In the following table an entry is the number of paths followed by the maximum signed gain in vertices for exactly that many hubs.

$$
\begin{array}{c|rr|rr}
 &\multicolumn{2}{c|}{n=23}&\multicolumn{2}{c}{n=36}\\
\text{hubs} &\text{paths}&\text{gain}&\text{paths}&\text{gain}\\ \hline
0&1&0&1&0\\
1&45&0&84&0\\
2&522&0&2156&0\\
3&2698&0&31813&0\\
4&9985&3&302729&0\\
5&28087&5&1995022&4
\end{array}
$$

## 2. Forbidden collections of pairs

If a hub touches two consecutive positions, insert it in that gap. Exclude this case from now on. A link is an unordered pair of positions with a common hub. We record the hub separately, since one may use any given hub at most once.

A path using $j$ hubs has $j+1$ nonempty path segments after removing those hubs from its vertex list. In the original order of $P$, the segments start at zero and end at $n-1$ collectively, leaving gaps $[x_i,y_i]$ where
$$
0\le x_1<y_1\le x_2<y_2\le\cdots\le x_j<y_j\le n-1.
$$
Equality between successive gaps permits a singleton segment. Exactly $\sum_i(y_i-x_i-1)$ positions are absent. For a gain, this is at most $j-1$. The first and last segments have forced locations and directions. The others may be permuted and independently reversed. Each consecutive pair of segments in this traversal asks for a specific link.

Conversely any such collection of links realized through **distinct** hubs is sufficient, by concatenating these disjoint segments. Thus the enumeration captures gains that skip positions, including all arrangements of singleton segments.

In **reroute.cpp**, generate enumerates gaps with a remaining deletion budget. The function record enumerates middle orders and directions and stores each possible last link as a forbidden pair for the corresponding choice of the other links. The arrays one and two handle single and double choices, and the array three is accessed with a sorted index and a table of nonempty entries. For four links we omit a template if some two or three of them already give a gain. All templates here require distinct hubs, so this omission is valid. Pairs of distance zero or one cannot come from a single traversal through one hub in our reduced search.

## 3. Why the main search is exhaustive

The central search starts with only path edges. Its demand at each internal position is one spoke and at each endpoint two. For a potential counterexample remove redundant spokes one at a time preserving minimum degree three. No removal creates a gain, and all hubs remain attached. Now each hub of degree above three has only positions of degree exactly three among its contacts, since otherwise the corresponding spoke could still be removed.

Maintain a partial graph. The mask req indicates positions still below degree three. The matrix ban rules out links on a fresh hub by the previous templates with previously chosen links from distinct hubs. It also excludes equal and adjacent contacts. For every new link each relevant table contribution is merged using only previously present links on different hubs. This maintains the stated invariant. The matrix single keeps just equal or adjacent contacts and two-link exclusions.

Choose any deficient position $i$. The code prefers one with the fewest potential branches, using an upper estimate for old hubs. It tries the following extensions.

* Enlarge an existing hub by adding $i$. This requires all its current contacts to have degree at most three. Check the new links against the templates, excluding that hub itself when selecting earlier links. For the two-link table, single may include a pair from this same hub. Such a pair could never wrongly exclude a valid extension. A two-link gain has at most one skipped position, so at least one gap is a unit gap. Both links in one hub would put consecutive positions in that hub.
* Create a new hub with contacts $i,j,k$ with $j<k$, avoiding all forbidden pairs. Prevent later extension of that hub to positions at most $k$.
* In forming any new hub we must avoid increasing the degree of a position already at degree three which touches a hub of degree above three. The mask blocked implements this rule. For extensions, the newly added position is deficient anyway.

To see completeness, fix any spoke-minimal counterexample extending the current choices. At a deficient position some still missing contact must be supplied. If its hub is unseen, reveal it with the **two smallest** other contacts in its final neighborhood. This justifies the restriction on later extensions. If its hub has already appeared, enlarge it by that contact. The minimality rule holds at each stage as degrees only increase toward their final values. The forbidden-pair test never prunes a branch consistent with this graph. For a fresh triple it suffices to test all three of its pairs against ban, since no gain may take two links from that new hub.

In particular, a zero branch count is conclusive. Any actual branch reduces total unmet demand, initially $n+2$, by at least one. There is no assumption that the number of hubs is bounded in the input. At most $n+2$ need to be exposed before all demands are met. If the search reaches this point it prints the neighborhoods and exits with status one. An ordinary successful exhaustion has exit status zero.

The data structures use 32-bit position masks and 64-bit graph masks. For $n\le26$ there are at most 54 exposed vertices. The pair identifiers start at zero and are below $\binom n2$. For sorted identifiers $a\le b\le c$ the table index is $\binom{c+2}3+\binom{b+1}2+a$, within the allocated $\binom{\binom n2+2}3$ slots. For splitting a run, the initial triple choices at the root are numbered starting at zero. Part $i$ out of $s$ receives exactly those with number $i$ modulo $s$. All descendants stay in that part.

## 4. A separate exhaustion for the exact cutoff

The second program **independent.cpp** handles up to three hubs per gain. It uses a separate pairing enumeration. Pair the $2j$ ends of the gaps in every way and test the resulting itinerary by starting at the first end and alternating the proposed links and the retained segments. Accept the pairing only if the walk uses all $j$ links before it reaches the final end. The end slots are distinct even if two slots occupy the same physical singleton.

This algorithm freezes the entire neighborhood of each fresh hub at creation. At a chosen deficient position it enumerates every clique of size at least three containing that position in the graph of allowed pairs. Every admissible hub appears this way. There is no minimality pruning, no canonical extension order and no bound of three on the hub degrees. When a hub is added, the earlier link list is frozen at its previous length. To exclude a pair on a future third hub via a three-link template, the code combines a link on the new hub with just one link from the frozen prefix. No two of the three links can have the same hub.

## 5. Results and reproduction

For $k=3$ the primary and secondary programs both exhaust every $2\le n\le22$ without a survivor. They respectively visit 17,882,000 and 148,058,824 search nodes at $n=22$. The numbers differ because the two search trees are different. The $k=4$ program exhausts all $2\le n\le26$. The totals at 24, 25 and 26 are 32,634,065, 162,757,918 and 927,922,303 nodes respectively. Cases with a sole path vertex are impossible as every hub must have three distinct neighbors and every edge off the path must join the two classes.

At each size the exhaustion proves nonexistence in the **avoidance** problem and thus existence of a gain for every input. Combining with the examples proves the theorem. For comparison, Loungeless on [Left to Solve](https://lefttosolve.com/p/mo-251558) gave the two-hub threshold at 14 positions. The independent program also checks through 13 for two hubs.

The archive includes the C++17 programs and deterministic logs. See the README for commands. The full script checks witness paths, independent search results, and the primary counts stratified by number of hubs. For split runs the totals count the common root just once. The note gives a finite computer-assisted proof proposal and has no Lean verification.

The discovery routines for the larger examples are included separately. Fixing marked positions restricts the examples considered in that search alone. The proof of the lower bounds on $b_k$ makes no such restriction.
