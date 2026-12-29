# Longer paths through outside vertices

These manuscripts give proposed partial results by PythonProgrammer77 with Codex for [MathOverflow 251558](https://mathoverflow.net/questions/251558) and the [revised ST conjecture](https://arxiv.org/abs/2612.21926). The unrestricted existence question remains open here. Both papers await independent review.

Every nonpath edge joins a path position to an outside vertex. The minimum degree is at least three. A gain is a longer simple path with the same endpoints, and its cost counts the outside vertices it uses.

## Main results

The [first paper](https://github.com/PythonProgrammer77/longer-paths/blob/main/path-cost.pdf) gives three theorems without computer verification as a premise. See also [paper.md](paper.md).

* If at most $h$ outside vertices cover the path, the maximum number of positions avoiding a gain of cost at most three has order $h^2$. With cost at most four the order drops to $h^{3/2}$. The examples allow the new path to skip positions. The upper bounds even give new paths visiting every position.
* On $(2k+1)(k+1)+1$ positions the minimum cost of a gain can equal $k+1$, for every integer $k\ge2$. Every outside vertex in this example has degree three.
* When every vertex has degree three, examples can still force a cost at least logarithmic in path length.

The [second paper](https://github.com/PythonProgrammer77/longer-paths/blob/main/short-paths.pdf) gives a finite computer-assisted proof without upper degree restrictions. See also [small.md](small.md).

* Every path on at most 22 positions has a gain of cost at most three. The 23-position witness shows this cutoff is sharp.
* Every path on at most 26 positions has a gain of cost at most four. The 36-position witness requires five. The first failure of the four-vertex test is thus between 27 and 36 inclusive.

## Checking the finite proof

Compile either LaTeX source twice with pdflatex. The two Markdown files have the same mathematical content. For an inexpensive independent check of the examples, use the following commands.

~~~sh
g++ -O3 -std=c++17 direct.cpp -o direct
./direct 5 <examples.txt | diff -u direct.log -
head -n2 examples.txt >first-two.txt
python3 witness.py first-two.txt 5
~~~

The C++ and Python programs enumerate actual simple paths. Each line in examples.txt gives the tag SAT, number of positions and one neighborhood mask per outside vertex. The first two lines supply the witnesses in the theorem. There are additional examples on 37, 41 and 44 positions. In direct.log, the three numbers before a path are its cost, the count of paths at that cost and the largest gain at that cost.

For the exact three-vertex cutoff, the following runs the second search alone, including its check of the known two-vertex bound.

~~~sh
g++ -O3 -march=native -std=c++17 independent.cpp -o independent
for n in $(seq 2 13); do ./independent "$n" 2; done >replay.log
for n in $(seq 2 22); do ./independent "$n" 3; done >>replay.log
diff -u independent.log replay.log
~~~

For the complete verification use **bash rerun.sh 7** on a machine with seven workers available. With no argument the script runs sequentially. The final sizes are substantial and the full run may take hours of CPU time. The script writes fresh output in a new temporary directory and compares it with the stored logs. There are no required libraries beyond a C++17 compiler, Python 3 and the shell utilities used in the script.

The primary log reroute.log gives the cost bound, number of positions, part number, total parts, node count and the same count partitioned by how many hubs have been introduced. The first layer is the root. The independent log gives the bound, size and count. To check completeness of the stored ranges and sum the counts with one root per size use **python3 tally.py 26**. The output is totals.log.

Run **python3 construction.py** to check the explicit gain from Section 8 of the first paper for every k from 2 through 100. Its printed examples for k from 2 through 4 can be fed to direct.cpp. The corresponding runs are in construction.txt and construction.log.

## Optional search for examples

The SAT code is included for discovery only. Neither lower bound uses it. It searches the restricted family of Section 1 of the second paper, with successive distances between the marked positions specified as digits from 3 through 9. Here is an example using the python-sat package with CaDiCaL 1.9.5.

~~~sh
g++ -O3 -std=c++17 clauses.cpp -o clauses
python3 sat.py cd19 5555555 | grep '^SAT ' > candidate.txt
./direct 5 < candidate.txt
~~~

The search can return different witnesses. The two direct verifiers check the archived examples independently of their discovery.

A [separate paper on hypergraphs of Berge girth five](https://github.com/PythonProgrammer77/girth-five-hypergraphs) arose from the work on the asymptotic lower bounds.
