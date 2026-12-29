# How many outside vertices can a longer path require?

PythonProgrammer77 with Codex, December 2026  
Proposed partial results on MathOverflow 251558

## 1. A sharp change in exponent

Let $P$ be an $s$–$t$ path on $n$ vertices, called positions. All other edges of a finite simple graph join positions to outside vertices. We call the latter hubs. Every degree is at least three. A gain is a simple $s$–$t$ path with more than $n$ vertices. Cost here means the number of hubs used. Skipping positions is allowed.

Costalonga's question [1] asks whether a gain always exists. The case with hubs of degree two behaves differently [2]. Here we bound the number of positions in terms of how many hubs suffice to cover them, meaning that each position has at least one neighbor among these hubs.

**Theorem 1.** Let $F_k(h)$ be the largest $n$ of such an example with at most $h$ hubs and without a gain of cost at most $k$. Then as $h$ tends to infinity,
$$
F_2(h)=\Theta(h^2),\qquad
F_3(h)=\Theta(h^2),\qquad
F_4(h)=\Theta(h^{3/2}).
$$
The same orders hold if an arbitrary number of hubs is allowed with a cover of size at most $h$. The upper bounds force gains retaining **all** positions. The examples for the lower bounds have gains, but all gains exceed the specified cost.

Thus any counterexample to [1] requires $\Omega(n^{2/3})$ hubs even in a smallest cover. The obstruction to gains using at most three hubs can already occur with only $O(\sqrt n)$ hubs.

**Theorem 2.** For every integer $k\ge2$ there is an example with
$$
n=(2k+1)(k+1)+1,\qquad |V(G)\setminus V(P)|=(2k+1)k,
$$
in which the minimum cost of a gain is **exactly** $k+1$. Moreover, a gain of that cost visits every position. Thus the cost can grow at least as $\sqrt{n/2}-O(1)$, even when every hub has degree three.

**Theorem 3.** For infinitely many $n$ there are examples with gains in which the least cost is at least $\tfrac12\log_5 n-O(\log\log n)$. Every vertex, including every hub, has degree exactly three in these examples.

The theorems concern the cost of improving the path. The unrestricted existence problem remains open here. A companion note gives sharper information at small $n$ by exhaustive search.

## 2. Four cuts and reversed cyclic orders

Choose one label per position from a fixed cover, recording a neighboring hub. Regard the $n-1$ consecutive gaps as directed pairs of labels in path order. Equal consecutive labels give a gain of cost one. If two ordered pairs coincide, cut the two gaps, reverse the intervening segment, and rejoin the two left ends through their common hub and the two right ends through theirs. The pairs are disjoint since the labels within a pair are distinct. Thus without a gain of cost at most two, $n-1\le h(h-1)$.

Partition the labels into two sets $L,R$ and keep the gaps directed from $L$ to $R$. Some partition keeps at least $(n-1)/4$ gaps by random independent fair choices. No two kept gaps share a position. Think of each selected gap as a cell of an array with rows in $L$ and columns in $R$, with its time given by its place along $P$. Give these times their cyclic order.

Consider a rectangle with four present cells $ax,ay,bx,by$. Cut the four gaps and join the exposed positions with equal labels through their four distinct hubs. For checking connectivity close the path by a temporary edge $ts$. After suppressing the uncut segments, the graph on the four hubs has one edge from the column of each cut to the row of the next cyclic cut. It is bipartite and 2-regular. It is disconnected exactly if it is two doubled edges. Starting the circular list with $ax$, this happens precisely in the orders
$$
(ax,ay,by,bx),\qquad (ax,bx,by,ay).
$$
Indeed both occurrences of a column must be followed by the same row. In every other case we have a single cycle, and deleting the temporary edge gives a gain retaining all positions.

Suppose there is no such gain. For any two rows $a,b$, draw on the time circle the clockwise arc from $ax$ to $bx$ for each common column $x$. The two permitted orders above say that any two arcs are strictly nested. Hence they form a chain. Cutting the circle outside the largest arc shows that the common columns occur in reversed cyclic order in the two rows.

By the intersection-reverse theorem of B. Janzer, O. Janzer, Methuku and Tardos [3, Theorem 1.5], $h$ such cyclic lists on subsets of $h$ symbols have total size $O(h^{3/2})$. Pad with empty lists and unused symbols as needed. This bounds the number of kept gaps and proves the upper bounds.

**Counting gains.** There are absolute constants $C,c>0$ such that, if no gain of cost at most two exists and $n\ge Ch^{3/2}$, there are at least
$$
c\,n^5/h^6
$$
different gains of cost four retaining every position. Indeed fix the partition just used and write $e\ge(n-1)/4$ for its number of cells. Let $B$ count rectangles giving a connected rerouting. Distinct rectangles delete different path edges.

Sample each of the $h$ labels with probability $p$ independently. If $X$ labels survive, the surviving cells are at most $C_0 X^{3/2}$ plus the number of surviving connected rectangles, for an absolute $C_0\ge1$. To see this, delete a cell from each such rectangle. Deletion cannot change the order within any remaining rectangle, so the reversed-order argument applies. Taking expectations and using $\mathbb E X^{3/2}\le(\mathbb E X^2)^{3/4}$ yields
$$
p^2 e\le 2C_0(ph)^{3/2}+p^4 B
$$
whenever $ph\ge1$. Choose $p=(4C_0h^{3/2}/e)^2$. This is at most one for sufficiently large $C$ and has $ph\ge1$ since $e\le h^2$. Consequently $B\ge e/(2p^2)$, proving the bound.

## 3. An obstruction that allows skipped positions

In the constructions, consecutive positions of the word carry hub labels. Each position has one label except for the two endpoints, where we supply a second label. Join each position to its indicated hubs and keep all path edges.

A candidate gain using $j$ hubs retains exactly $j+1$ nonempty segments of $P$, possibly singletons, traversed in some order and orientation. These are the maximal runs using only path edges. In the original order they leave $j$ gaps between the ends of successive segments. A gap of length $d$ means $d$ consecutive path edges have been cut, with $d-1$ positions skipped. As fewer than $j$ positions were skipped, the sum of the gap lengths is at most $2j-1$.

Mark the two ends of each gap with the hubs used at those exposed ends. These are well defined. At an endpoint of $P$ a path using a hub uses only one. An internal singleton needing two different hubs is impossible in a word with only one label at internal positions. Each used hub occurs exactly twice, at different positions. Regard a gap as an undirected edge between its end labels, weighted by its length. This multigraph is 2-regular, allowing loops and parallel edges. Some circuit of $k\le j$ gaps has total length at most $2k-1$, by summation over the components.

**Circuit test.** To prevent all gains of cost at most $K$, it suffices to rule out such circuits for $1\le k\le K$. The gaps are edge-disjoint intervals of the physical path. Each switch at a hub takes place between two different positions. In expanding each gap to its successive unit steps, we use each physical step at most once.

## 4. Separating pieces and forcing an explicit gain

Here is a device used in both Theorems 1 and 3. It has two purposes. We can join separate words without creating any short candidate circuit across joins, and we can still exhibit a longer path.

**A long connecting word.** Fix $g\ge4$. Take a finite connected simple 6-regular graph of girth at least $g$ with at most $C5^g$ vertices. Here is an existence proof. A radius-$g$ ball at maximum degree six has at most $D=1+6\sum_{i=0}^{g-1}5^i$ vertices. On $2D+1$ vertices maximize the number of edges subject to the degree and girth bounds. If the graph is not regular, take two units of degree deficiency at vertices $x,y$, allowing $x=y$, possible by parity. Choose $u$ outside both balls. It has degree six since otherwise $ux$ could be added. Pick a neighbor $v$. Delete $uv$ and add $ux,vy$. Both ends of the removed edge were at distance at least $g$ from $x,y$. A new short cycle would have to use both new edges. It would either use a remaining path from $u$ to $v$, of length at least $g-1$, or contain a remaining path between the two distant sets. This contradiction proves regularity. Take a component.

In this graph delete an edge $uv$ and take an Euler trail of the rest from $u$ to $v$. Such a trail results by starting just after that edge in an Euler circuit. As a word, this list has exactly three occurrences of each label, including $u,v$. Its consecutive label pairs are distinct undirected edges, and its first and last labels are now at graph distance at least $g-1$.

**Joining rule.** Between any two successive pieces insert one such connecting word, always with fresh labels. The main pieces may share labels with each other but use none of the special labels below. Any circuit from Section 3 of total length below $g$ must stay out of every connecting word. Indeed, a closed walk confined there gives a closed trail with no repeated edge, impossible by the girth. A walk entering from outside has to use the two different boundary steps since it cannot reuse a physical step. Within the word it would have to travel between labels at distance at least $g-1$. At the two ends of the entire path, either of two labels may be used on a boundary step, but the step is still available only once.

**Guaranteeing a gain.** Use $g$ new labels $C_0,\ldots,C_{g-1}$. Take as the first piece one position carrying both $C_0,C_1$ and as the last piece one position carrying both $C_2,C_3$. In between put the following two-position pieces in order, with subscripts modulo $g$,
$$
(C_0,C_1),\qquad
(C_{j+1},C_j)\quad (1\le j\le g-1).
$$
Follow the pairs by one single-position piece per label $C_4,\ldots,C_{g-1}$ and then the desired main pieces, all before the last piece. Apply the joining rule between every two successive pieces. Each $C_i$ occurs at three different positions. Below length $g$, a test circuit must avoid all special pieces, since after excluding the connectors the only unit steps on the special labels form a simple $g$-cycle.

Cut the $g$ indicated pairs and reconnect equal labels of the cuts through their respective hubs. For clarity we check this order of cuts here and use it again in Section 8. Close $P$ by a temporary edge between its endpoints. Number the remaining segments $0,\ldots,g-1$, with segment zero across the closure and segment $j\ge1$ between cuts $j-1$ and $j$ in the physical order. The connections on segments are
$$
1\!-\!2,\qquad j\!-\!(j+2)\ (1\le j\le g-3),\qquad
(g-2)\!-\!0,\qquad(g-1)\!-\!0.
$$
The step-two links form two chains on $1,\ldots,g-1$, allowing singleton chains. The other three links close these into one cycle. This argument also works for $g=3$ as an order-of-cuts observation. Deleting the temporary edge gives an $s$–$t$ path retaining every position and gaining $g$ vertices.

For Theorem 3 use **no main pieces**. All vertices have degree three. We have a gain, yet the circuit test implies $2j-1\ge g$ for every gain of cost $j$. The number $n$ of positions tends to infinity and is $O(g5^g)$. Thus the minimum cost is at least $\tfrac12\log_5 n-O(\log\log n)$, since either $g\ge\log_5 n$ or $\log g=O(\log\log n)$.

## 5. A common way to concatenate blocks

For Theorem 1 take $g=8$ in the joining construction. Each main piece has a succession of blocks, indexed by an orbit of a permutation $T$ on a set of tuples. For a tuple $e$ of length $r=2$ or $3$, a block has $m$ positions, where $m$ is a multiple of $r$ and $m\ge8$. At layer $i\in\{0,\ldots,m-1\}$ its label is the pair
$$
(i,e_{i\bmod r}).
$$
Each layer is a separate alphabet. The permutation acts by a fixed permutation on each coordinate alphabet. Use every tuple once, concatenating the blocks in orbit order, starting anywhere on the orbit. Use one main piece per orbit.

Here is the local reason for this choice of joins. Suppose a circuit of at most seven total steps stays in the main pieces. Project it onto the cycle of $m$ layers, traversing each gap in whichever direction the circuit dictates. A switch leaves the layer unchanged. This closed walk has length less than $m$, so it lifts to a closed walk on the integer line. Its length is even and its range is at most three. Shift the lift by a multiple of $m$ so that its minimum lies between $0$ and $m-1$.

If the lift crosses $m$, shift the tuple at each occurrence in the upper part of the lift back by $T^{-1}$. All the unit steps of each gap now belong to one common tuple for that gap, even if it crossed a join. Equality at a switch is preserved, because occurrences in the same layer have the same lifted index and hence undergo the same coordinate permutation. At every switch the tuples of the two incident gaps are different. Otherwise the actual tuple and layer would be identical on the two legs, specifying the same physical position. This is forbidden by the circuit test. These statements also apply if the occurrences lie in different main pieces.

A one-gap circuit is impossible since a gap would have to return to its layer. For $k=2,3,4$ the length of a circuit that could pass the test is at most $2,4,6$, respectively, by evenness.

## 6. Three hubs

Use two coordinate alphabets of sizes $q$ and $q+1$, the full Cartesian product, $m=8$ layers, and simultaneous addition of one modulo the two sizes for $T$. There is one orbit because the sizes are coprime. Each label occurs at least $q$ times.

For $k=2$ both gaps must have length one. The two switches force equality of both coordinates, contradicting the distinctness at a switch. For $k=3$, the only possible lengths are $1,1,2$. The two unit gaps share a switch in one coordinate. Their other ends must agree in the other coordinate, since the length-two gap preserves that coordinate. Again the two tuples coincide at a switch, a contradiction.

Thus for $q\ge3$ we have $8q(q+1)+O(1)$ positions on $8q+O(1)$ hubs, with minimum gain cost at least four. This proves both quadratic lower bounds.

## 7. Four hubs

We need triples with two properties. They form a linear hypergraph of Berge girth at least five, and they have an automorphism with long orbits. We give the details via the affine polarity graph, closely related to the construction of Lazebnik and Verstraëte [5].

For a prime $q>3$, take vertices $(x,y)\in\mathbb F_q^2$, joining distinct vertices when
$$
y+y'=xx'.
$$
There is at most one common neighbor of distinct vertices, by subtracting the two equations. Thus there are no four-cycles. Each choice of three different first coordinates specifies a unique triangle, since the three equations for the second coordinates have determinant of magnitude two over the integers. Every triangle arises this way, since two vertices with the same first coordinate cannot have a common neighbor.

Use triangles as hyperedges. Two share at most one vertex by uniqueness of a common neighbor. A Berge triangle would give an ordinary triangle on the three intersection vertices. Each of its pairs belongs to just this triangle, contradicting distinctness of the three hyperedges. A Berge four-cycle would give a graph four-cycle.

The map
$$
T(x,y)=(x+1,y+x+1/2)
$$
preserves adjacency. It has order $q$ by iteration, and no triangle is fixed by a nontrivial power, since its three first coordinates would be invariant under a nonzero translation. In each orbit order one triple arbitrarily and transport that ordering by $T$. Regard the coordinates as three separate copies of the vertex set. Splitting vertices in this fashion preserves the asserted girth. Indeed a short cycle would project to a closed nonbacktracking walk in the original incidence graph, with consecutive vertices inside each triple still distinct and consecutive triples still different. Such a walk contains a cycle of at most its length.

Simultaneously delete all triples meeting a coordinate vertex of degree one or two, and repeat to stability. This preserves the symmetry. Each coordinate vertex accounts for at most two deleted triples in total, so at least $\binom q3-6q^2$ triples survive. Ignore unused coordinate vertices. There are $\Theta(q^3)$ triples and $O(q^2)$ orbits. In the construction of Section 5 take these tuples, $r=3$, and $m=9$ layers. Every used label occurs at least three times.

Consider a circuit as in Section 5. Whenever all its gaps have length one or two, they join different coordinates of their assigned triples. The switches give common coordinate vertices between consecutive, different triples. This gives a closed nonbacktracking walk of length $2k\le8$ in the incidence graph, impossible by the girth property. The only remaining possibility is $k=4$ with lengths $3,1,1,1$. The gap of length three has identical coordinate vertices at its two ends after the adjustment in Section 5. Suppressing that gap leaves three ordinary edges between coordinate vertices, forming a triangle since each edge has distinct ends. Those three edges must belong to a single triple. Indeed if two come from one triple, linearity forces the third into it as well, and if all three come from different triples there is a Berge triangle. But consecutive unit gaps among these three have different triples at their switch. This proves the obstruction.

There are $\Theta(q^3)$ main positions. There are at most $9q^2$ main labels and $O(q^2)$ further labels since each connecting word has constant size. All degrees are at least three. For every sufficiently large allowance $h$ one may choose a prime $q$ of order $\sqrt h$ small enough to respect the allowance by Bertrand's postulate. This proves the last lower bound of Theorem 1.

## 8. An exact cost from widely separated positions

To prove Theorem 2 set $m=2k+2$. On the path mark $m$ positions $A_0,\ldots,A_{m-1}$ in order, beginning and ending at the two endpoints, with exactly $k$ ordinary positions $v_{i,1},\ldots,v_{i,k}$ between $A_i$ and $A_{i+1}$ for $0\le i\le m-2$. Read **subscripts of marked positions** modulo $m$. There is no interval wrapping around from the last position to the first.

Give each ordinary position a private hub, with exactly three neighbors as follows.
$$
\begin{array}{ll}
v_{i,t},\ A_{i+1},\ A_{i+2} & (1\le t<k),\\
v_{i,k},\ A_{i+2},\ A_{i+3} & (t=k).
\end{array}
$$
Every ordinary position and every hub has degree three. With all $m$ intervals present each marked position would have $2k$ spokes. Omitting the last interval loses at most $k$ of them, so even the endpoints have the required degree.

Suppose there is a gain using $j\le k$ hubs. The segment count in Section 3 gives $j$ gaps of positive lengths summing to at most $2j-1$. In particular each length is at most $j\le k$, so each gap has at most one marked end. At each position the number of incident gap ends equals the number of used spokes there, since the path degrees before and after rerouting agree at each retained position. This counts multiplicities, including two ends at an internal singleton.

Each used hub needs at least one marked position among its two path neighbors. There are at most $j$ marked gap ends in total, so equality holds throughout. Each gap has one marked and one ordinary end. Each used hub connects its private ordinary position to one marked position.

For each gap starting the count at its marked end $A_s$, go across the gap to its ordinary end and then through that end's hub to $A_t$. Record the forward increment $t-s$ modulo $m$, represented by an integer in $[0,m-1]$. The sum of increments is divisible by $m$, since the multiset of starting marks equals the multiset of finishing marks.

For a gap going right from $A_s$ the increment is one or two, except that a length-$k$ gap allows two or three. For a gap going left the ordinary position belongs to the preceding interval. The increment is zero or one, or one or two if that ordinary position is the last in the interval. An increment of zero therefore requires length at least two.

Not all increments vanish because the average length is below two. At most one gap has length $k$, since the sum of the lengths minus one per gap is at most $j-1\le k-1$. The sum of increments lies between $1$ and $2j+1\le 2k+1<m$, a contradiction.

For the matching gain, cut the unit gap to the **right** of $A_0$ and the unit gaps to the **left** of $A_2,A_4,\ldots,A_{2k}$. For $0\le j\le k$ call the ordinary end of the cut at $A_{2j}$ by the name $u_j$. Connect $u_j$ through its hub to $A_{2j+2}$, using modular indexing as above.

Write $g=k+1$ and call the hub of $u_j$ by the name $C_{j+1}$, with its subscript reduced modulo $g$. On the exposed ends the order of hub labels is precisely the order of pairs checked in Section 4. Consequently the path is connected and gains $k+1$ vertices. This proves Theorem 2.

## References and credit

1. J. Costalonga, [A conjecture on longest paths in a bipartite+path graph](https://mathoverflow.net/questions/251558), MathOverflow, 2016.
2. R. Du and X. Zhan, [The ST conjecture on longest paths and its revised version](https://arxiv.org/abs/2612.21926), 2026.
3. B. Janzer, O. Janzer, A. Methuku and G. Tardos, [Tight bounds for intersection-reverse sequences, edge-ordered graphs and applications](https://arxiv.org/abs/2411.07188), Theorem 1.5.
4. [Left to Solve, mo-251558](https://lefttosolve.com/p/mo-251558). The desk notes by Valdemar1703 on four cuts in a complete three-by-three array motivated the array argument in Section 2.
5. F. Lazebnik and J. Verstraëte, [On hypergraphs of girth five](https://www.combinatorics.org/ojs/index.php/eljc/article/view/v10i1r25), Electronic Journal of Combinatorics 10 (2003), R25.

A separate manuscript on [Berge girth five for all fixed uniformities](https://github.com/PythonProgrammer77/girth-five-hypergraphs) grew out of studying more general blocks. Only the elementary triangle construction proved above is needed here.
