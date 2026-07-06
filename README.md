# heap_priority_system
Implemented a Feline Triage &amp; Adoption Priority System using heap data structure

Objective:
<ul>
<li>• Array-based binary heap with mode-dependent comparator.</li>
<li>• Priority-based extraction using a unified service command.</li>
<li>• Key recomputation + O(n) heapify on mode changes.</li>
<li>• Heap-based priority queue with linear search for name-based updates and removals.</li>
<li>• Clean dynamic memory management and deterministic output formatting.</li>
</ul>

Background Story
Welcome to The Scratching Post, the largest feline triage and adoption center in Mew York City. From
sun‑kissed strays to elderly long‑timers, the center cares for thousands of cats each year.
But with rising rescue numbers, the staff can no longer manually decide: which cats need urgent medical
care, which cats are ideal for same‑day adoption, which cats should temporarily remain in quarantine, how
shifting conditions (age, injuries, health changes) affect priority, and how special campaigns (like Featured
Breed Week) influence adoptability.
They now turn to you, the center’s most trusted systems engineer, to implement a dynamic, heap‑driven
priority engine capable of:
• Ranking cats in Adoption Mode (max‑heap),
• Ranking cats in Triage Mode (min‑heap),
• Automatically recalculating priorities when modes change,
• Supporting cat attribute updates,
• Enforcing Quarantine Protocols,
• Respecting Featured Breed bonuses,
• And handling all shelter operations through a consistent command language.
3
Your system must be fast, memory‑safe, and perfectly deterministic, no surprises allowed when real cats’
wellbeing is on the line.
System Overview
The system maintains a live collection of cats. For each cat, the system computes a priority key, based on
the current mode and stores the cat in a heap. Cats are identified by name using a linear search over the
heap array when updates or removals are requested. Two global modes exist: 1) Adoption - A max‑heap
ranking cats with the highest adoptability score at the top, and 2) Triage - A min‑heap ranking cats with
the lowest (most urgent) triage score at the top. The default mode is Adoption. Switching modes forces
a full key recompute and heap rebuild. Please check the provided structure named Cat to see the attributes
a Cat type object will store. The following are the scoring formulae for the two global modes (Adoption
and Triage):
Mode 1: Adoption (Max-Heap)
base = 1.6 * friendliness + 1.1 * health - 0.7 * age
mult = (breed == featured ? alpha : 1.0)
adoption_key = base * mult + (-1e-6 * arrival_id)
Higher is better. So, higher key ranks higher; tie‑breakers ⇒ lexicographically smaller name, then
smaller arrival_id.
Mode 2: Triage (Min-Heap)
triage_key = (100-health)*2.0 + max(0, age-12)*1.0 - 0.05*friendliness
Lower = more urgent. So, lower key ranks higher; tie‑breakers ⇒ lexicographically smaller name, then
smaller arrival_id.
Serving Cats:
The system provides a unified SERVE command that removes and processes the
highest-priority cat based on the current mode.
• In ADOPTION mode, SERVE adopts the highest-priority non-quarantined cat (max-heap
behavior).
• In TRIAGE mode, SERVE treats the most urgent cat (min-heap behavior).
Switching modes changes the interpretation of priority but does not change the underlying heap structure.
Additionally, a quarantine protocol needs to be implemented. A quarantined cat (quarantine = 1)
cannot be adopted. However, a quarantined cat can be treated in TRIAGE mode. In ADOPTION mode: the
system extracts top cats until it finds a non‑quarantined one, skipped quarantined cats are temporarily stored
and reinserted afterwards. If only quarantined cats exist, the system will print: “No adoptable cats
available.” Quarantine does not affect numeric priority values, only adoption eligibility.
Commands and Input Specifications
The first line:
q (number of commands)
Then q lines of:
• Add a cat: ADD <name> <breed> <age> <friendliness> <health>
• Update a cat: UPDATE <name> <FIELD> <value>
• Remove a cat: REMOVE <name>
• View top cat: PEEK
• Serve top-priority cat: SERVE
• Change mode
o MODE ADOPTION
o MODE TRIAGE
4
• Set/reset featured breed
o FEATURED <breed> <alpha>
o FEATURED NONE 1.0
• Print top k (non‑destructively): PRINT <k>
• Quit: QUIT

Runtime and Memory Requirements
Runtime:
• Insert: O(log n)
• Update by name: O(n)
• Remove by name: O(n)
• Serve: O(log n)
• Mode / Featured change: O(n)
• PRINT k: O(k log n) using a temporary heap
• n ≤ approximately 5,000 cats
Memory:
• All strings are dynamically allocated with only the required space needed
• Free all dynamically allocated memory (cats, strings, heap, featured breed)
• No memory leaks permitted
