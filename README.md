# heap_priority_system
Implemented a Feline Triage &amp; Adoption Priority System using heap data structure

Objective:
<ul>
<li>Array-based binary heap with mode-dependent comparator.</li>
<li>Priority-based extraction using a unified service command.</li>
<li>Key recomputation + O(n) heapify on mode changes.</li>
<li>Heap-based priority queue with linear search for name-based updates and removals.</li>
<li>Clean dynamic memory management and deterministic output formatting.</li>
</ul>

Background Story
Welcome to The Scratching Post, the largest feline triage and adoption center in Mew York City. From sun‑kissed strays to elderly long‑timers, the center cares for thousands of cats each year. But with rising rescue numbers, the staff can no longer manually decide: which cats need urgent medical care, which cats are ideal for same‑day adoption, which cats should temporarily remain in quarantine, how shifting conditions (age, injuries, health changes) affect priority, and how special campaigns (like Featured Breed Week) influence adoptability. They now turn to you, the center’s most trusted systems engineer, to implement a dynamic, heap‑driven

priority engine capable of:
• Ranking cats in Adoption Mode (max‑heap),
• Ranking cats in Triage Mode (min‑heap),
• Automatically recalculating priorities when modes change,
• Supporting cat attribute updates,
• Enforcing Quarantine Protocols,
• Respecting Featured Breed bonuses,
• And handling all shelter operations through a consistent command language.

Your system must be fast, memory‑safe, and perfectly deterministic, no surprises allowed when real cats’ wellbeing is on the line. 


System Overview:

The system maintains a live collection of cats. For each cat, the system computes a priority key, based on the current mode and stores the cat in a heap. Cats are identified by name using a linear search over the heap array when updates or removals are requested. Two global modes exist: 1) Adoption - A max‑heap ranking cats with the highest adoptability score at the top, and 2) Triage - A min‑heap ranking cats with the lowest (most urgent) triage score at the top. The default mode is Adoption. Switching modes forces a full key recompute and heap rebuild. Please check the provided structure named Cat to see the attributes a Cat type object will store. The following are the scoring formulae for the two global modes (Adoption
and Triage):


Runtime and Memory Requirements <br>
Runtime: <br>
<ul>
  <li>Insert: O(log n)</li>
  <li>Update by name: O(n)</li>
  <li>Remove by name: O(n)</li>
  <li>Serve: O(log n)</li>
  <li>Mode / Featured change: O(n)</li>
  <li>PRINT k: O(k log n) using a temporary heap</li>
  <li>n ≤ approximately 5,000 cats</li>
</ul>
<br>
Memory: <br>
<ul>
  <li>All strings are dynamically allocated with only the required space needed</li>
  <li>Free all dynamically allocated memory (cats, strings, heap, featured breed)</li>
  <li>No memory leaks permitted</li>
</ul>
