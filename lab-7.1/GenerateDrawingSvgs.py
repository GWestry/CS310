from pathlib import Path
from html import escape

OUT = Path(__file__).resolve().parent / "Traces"
OUT.mkdir(parents=True, exist_ok=True)

problems = [
    ("ReverseLinkedList", "Reverse Linked List",
     "reverseLinkedList(head)",
     "1 -> 2 -> 3 -> 4 -> NULL",
     ["reverse(1)", "reverse(2)", "reverse(3)", "reverse(4)"],
     "reverse(1) | reverse(2) | reverse(3) | reverse(4)",
     "4 -> 3 -> 2 -> 1 -> NULL",
     "Before: 1->2->3->4->NULL",
     "Output: 4->3->2->1->NULL",
     "O(n) time | O(n) stack",
     "empty list | one node"),
    ("MiddleLinkedList", "Find Middle",
     "middle(slow, fast)",
     "1 -> 2 -> 3 -> 4 -> 5 -> NULL",
     ["middle(1,1)", "middle(2,3)", "middle(3,5)", "base"],
     "slow=1 | slow=2 | slow=3",
     "Pointer to node 3",
     "Before: 1->2->3->4->5",
     "Output: middle=3",
     "O(n) time | O(n) stack",
     "empty | one node | even count"),
    ("DetectCycle", "Detect Cycle",
     "hasCycle(slow, fast)",
     "1 -> 2 -> 3 -> 4 -> 2",
     ["cycle(1,2)", "cycle(2,1)", "cycle(3,3)", "base"],
     "slow advances 1 | fast advances 2",
     "slow == fast",
     "Before: 1->2->3->4->2",
     "Output: true",
     "O(n) time | O(n) stack",
     "empty | one self-loop | acyclic"),
    ("MergeSortedLists", "Merge Sorted Lists",
     "merge(a, b)",
     "A: 1->3->5 | B: 2->4->6",
     ["merge(1,2)", "merge(3,2)", "merge(3,4)", "merge(5,4)"],
     "merge(1,2) | merge(3,2) | merge(3,4)",
     "1 -> 2 -> 3 -> 4 -> 5 -> 6",
     "Before: A=1->3->5, B=2->4->6",
     "Output: 1->2->3->4->5->6",
     "O(n+m) time | O(n+m) stack",
     "either list empty | duplicates"),
    ("RemoveDuplicates", "Remove Duplicates",
     "dedupe(head)",
     "1 -> 2 -> 1 -> 3 -> 2 -> NULL",
     ["dedupe(1)", "remove(1)", "dedupe(2)", "remove(2)"],
     "dedupe(1) | dedupe(2) | remove equal values",
     "1 -> 2 -> 3 -> NULL",
     "Before: 1->2->1->3->2",
     "Output: 1->2->3",
     "O(n^2) time | O(n) stack",
     "all equal | consecutive | none"),
    ("PartitionLinkedList", "Partition Linked List",
     "partition(head, x)",
     "3 -> 5 -> 1 -> 4 -> 2 | x=3",
     ["partition(3)", "partition(5)", "partition(1)", "partition(4)"],
     "node -> LOW or HIGH",
     "LOW=1->2 | HIGH=3->5->4",
     "Before: 3->5->1->4->2",
     "Output: low 1->2 | high 3->5->4",
     "O(n) time | O(n) stack",
     "x above/below all | equal values"),
    ("ReverseDoublyLinkedList", "Reverse Doubly Linked List",
     "reverseDoubly(head)",
     "1 <-> 2 <-> 3 <-> 4",
     ["reverse(1)", "reverse(2)", "reverse(3)", "reverse(4)"],
     "swap next and prev",
     "4 <-> 3 <-> 2 <-> 1",
     "Before: 1<->2<->3<->4",
     "Output: 4<->3<->2<->1",
     "O(n) time | O(n) stack",
     "empty | one node"),
    ("SortedDoublyInsertion", "Sorted Doubly Insertion",
     "insertSorted(head, value)",
     "1 <-> 3 <-> 5 | insert 4",
     ["insert(1)", "insert(3)", "insert(5)", "base"],
     "insert at 3 <-> 4 <-> 5",
     "1 <-> 3 <-> 4 <-> 5",
     "Before: 1<->3<->5",
     "Output: 1<->3<->4<->5",
     "O(n) worst | O(n) stack",
     "empty | head | tail | duplicate"),
    ("DeleteDoublyNode", "Delete Doubly Node",
     "erase(head, value)",
     "1 <-> 2 <-> 3 | delete 2",
     ["erase(1,2)", "erase(2,2)", "found", "unwind"],
     "delete 2; repair prev/next",
     "1 <-> 3",
     "Before: 1<->2<->3",
     "Output: 1<->3",
     "O(n) time | O(n) stack",
     "empty | missing | head | tail"),
    ("PairSumLinkedList", "Pair Sum",
     "pairSum(head, target)",
     "1 -> 4 -> 6 -> 9 | target 10",
     ["outer=1", "scan=4,6,9", "outer=4", "scan=6"],
     "outer + inner == target",
     "4 + 6 = 10",
     "Before: 1->4->6->9",
     "Output: true",
     "O(n^2) time | O(n) stack",
     "empty | one node | no pair"),
    ("FlattenMultilevelList", "Flatten Multilevel List",
     "flatten(node)",
     "1(child=3) -> 2",
     ["flatten(1)", "flatten(child=3)", "base", "flatten(next=2)"],
     "visit child then next",
     "1 -> 3 -> 2",
     "Before: 1 child->3, next->2",
     "Output: 1->3->2",
     "O(n) time | O(n) depth",
     "child-only | next-only | empty"),
    ("RotateDoublyList", "Rotate Doubly List",
     "rotate(head, k)",
     "1 <-> 2 <-> 3 <-> 4 | k=2",
     ["locate k", "cut 2", "tail=4", "reconnect"],
     "cut before 3; tail -> 1",
     "3 <-> 4 <-> 1 <-> 2",
     "Before: 1<->2<->3<->4",
     "Output: 3<->4<->1<->2",
     "O(n) time | O(n) recursive",
     "k=0 | k=n | k>n | negative"),
    ("CircularCycleLength", "Circular Cycle Length",
     "cycleLength(head)",
     "1 -> 2 -> 3 -> 4 -> HEAD",
     ["count(1)", "count(2)", "count(3)", "count(4)"],
     "cursor advances; count++",
     "cursor returns to HEAD",
     "Before: 1->2->3->4->1",
     "Output: length=4",
     "O(n) time | O(n) stack",
     "empty | one-node cycle"),
    ("SortedCircularInsertion", "Sorted Circular Insertion",
     "sortedInsert(head, value)",
     "1 -> 3 -> HEAD | insert 2",
     ["insert(1)", "insert(3)", "base", "repair link"],
     "1 -> 2 -> 3 -> HEAD",
     "2 inserted in sorted position",
     "Before: 1->3->HEAD",
     "Output: 1->2->3->HEAD",
     "O(n) worst | O(n) stack",
     "empty | head | tail | duplicate"),
    ("DeleteCircularNode", "Delete Node Without Head",
     "deleteAfter(node)",
     "1 -> 2 -> 3 -> HEAD",
     ["node 1", "node 2", "bypass 2", "base"],
     "1.next = 3; delete 2",
     "1 -> 3 -> HEAD",
     "Before: 1->2->3->HEAD",
     "Output: 1->3->HEAD",
     "O(1) time | O(1) space",
     "NULL successor | tail | one node"),
    ("SplitCircularList", "Split Circular List",
     "split(head)",
     "1 -> 2 -> 3 -> 4 -> HEAD",
     ["split(1,4)", "find midpoint", "close first", "close second"],
     "close 2->1 and 4->3",
     "1->2->1 | 3->4->3",
     "Before: 1->2->3->4->1",
     "Output: two circular lists",
     "O(n) time | O(n) traversal",
     "empty | one | odd | even"),
    ("Josephus", "Josephus Problem",
     "josephus(n, k)",
     "n=7 | k=3",
     ["josephus(7)", "josephus(6)", "josephus(5)", "josephus(1)"],
     "(position+k) mod n",
     "survivor=4",
     "Before: 1 2 3 4 5 6 7",
     "Output: position 4",
     "O(n) time | O(n) stack",
     "n=1 | k=1 | k>n"),
    ("SortStack", "Sort Stack Recursively",
     "sortStack(stack)",
     "TOP: 2,4,1,3",
     ["sort()", "pop 2", "pop 4", "pop 1"],
     "pop | recurse | sortedInsert",
     "TOP: 1,2,3,4",
     "Before: TOP 2,4,1,3",
     "Output: TOP 1,2,3,4",
     "O(n^2) time | O(n) stack",
     "empty | one | duplicates"),
    ("ReverseStack", "Reverse Stack",
     "reverseStack(stack)",
     "TOP: 3,2,1",
     ["reverse()", "pop 3", "pop 2", "pop 1"],
     "pop on descent | restore on unwind",
     "TOP: 1,2,3",
     "Before: TOP 3,2,1",
     "Output: TOP 1,2,3",
     "O(n^2) time | O(n) stack",
     "empty | one item"),
    ("PostfixEvalRecursive", "Postfix Expression",
     "eval(expression)",
     "+ 3 * 4 2",
     ["eval(+)", "eval(3)", "eval(*)", "eval(4)"],
     "4*2=8 | 3+8=11",
     "result=11",
     "Before: + 3 * 4 2",
     "Output: 11",
     "O(n) time | O(n) stack",
     "invalid | missing | divide zero"),
    ("BalancedParentheses", "Balanced Parentheses",
     "balanced(s, i)",
     "({[]})",
     ["i=0 '('", "i=1 '{'", "i=2 '['", "end"],
     "push (,{,[ | pop matching",
     "stack becomes empty",
     "Before: ({[]})",
     "Output: true",
     "O(n) time | O(n) stack",
     "wrong closer | unmatched | empty"),
    ("ReverseQueue", "Reverse Queue",
     "reverseQueue(queue)",
     "FRONT 1 2 3 4 REAR",
     ["pop 1", "pop 2", "pop 3", "pop 4"],
     "pop on descent | push on unwind",
     "4 3 2 1",
     "Before: 1,2,3,4",
     "Output: 4,3,2,1",
     "O(n) time | O(n) stack",
     "empty | one item"),
    ("EnqueueRecursive", "Recursive Enqueue",
     "enqueueRecursive(queue, values)",
     "1 2 3 4",
     ["enqueue 1", "enqueue 2", "enqueue 3", "enqueue 4"],
     "queue: 1 | 1,2 | 1,2,3 | 1,2,3,4",
     "1,2,3,4",
     "Before: empty queue",
     "Output: 1,2,3,4",
     "O(n) time | O(n) stack",
     "empty | duplicates"),
    ("InterleaveQueue", "Interleave Queue",
     "interleave(queue)",
     "FRONT 1 2 3 4 REAR",
     ["collect 1", "collect 2", "collect 3", "collect 4"],
     "halves: 1,2 | 3,4",
     "1,3,2,4",
     "Before: 1,2,3,4",
     "Output: 1,3,2,4",
     "O(n) time | O(n) temp",
     "empty | odd | one item"),
    ("GenerateBinaryNumbers", "Generate Binary Numbers",
     "generate(n)",
     "n=8",
     ["generate(2)", "generate(4)", "generate(6)", "generate(8)"],
     "enqueue 1,2,3,...",
     "1,2,3,4,5,6,7,8",
     "Before: empty output",
     "Output: 1..8",
     "O(n) time | O(n) output",
     "n=0 | n=1"),
    ("BinarySearchSortedList", "Binary Search Sorted List",
     "binarySearch(head, target)",
     "1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 | target=6",
     ["search 1..7 mid=4", "search 5..7 mid=6", "found", "return"],
     "discard 1..4 or select right range",
     "found node=6",
     "Before: 1->2->3->4->5->6->7",
     "Output: true",
     "O(n log n) | O(log n) stack",
     "below first | above last | duplicates"),
    ("QuickSortLinkedList", "Quick Sort Linked List",
     "quickSort(head)",
     "3 -> 1 -> 4 -> 2",
     ["quick(3)", "partition", "quick(less)", "base"],
     "less=1,2 | equal=3 | greater=4",
     "1 -> 2 -> 3 -> 4",
     "Before: 3->1->4->2",
     "Output: 1->2->3->4",
     "Average O(n log n) | worst O(n^2)",
     "sorted | reverse | duplicates"),
    ("MergeSortLinkedList", "Merge Sort Linked List",
     "mergeSort(head)",
     "4 -> 1 -> 3 -> 2",
     ["mergeSort(4,1,3,2)", "split", "merge halves", "base"],
     "4,1 -> 1,4 | 3,2 -> 2,3",
     "1 -> 2 -> 3 -> 4",
     "Before: 4->1->3->2",
     "Output: 1->2->3->4",
     "O(n log n) time | O(log n)",
     "empty | one | duplicates"),
    ("HeapSort", "Heap Build and Heap Sort",
     "buildHeap(a); heapSort(a)",
     "[3,1,4,2]",
     ["build index 1", "heapify 1", "heapify 0", "extract"],
     "largest child promoted; swap root",
     "[1,2,3,4]",
     "Before: [3,1,4,2]",
     "Output: [1,2,3,4]",
     "Build O(n) | sort O(n log n)",
     "empty | one | duplicates"),
    ("RecursiveInsertionSort", "Recursive Insertion Sort",
     "insertionSort(a, n)",
     "[4,1,3,2]",
     ["n=4", "n=3", "n=2", "n=1 base"],
     "insert last value; shift prefix",
     "[1,2,3,4]",
     "Before: [4,1,3,2]",
     "Output: [1,2,3,4]",
     "O(n^2) worst | O(n) stack",
     "sorted | reverse | duplicates"),
]

iterative_complexity = {
    "ReverseLinkedList": "Iterative O(n) time | O(1) space",
    "MiddleLinkedList": "Iterative O(n) time | O(1) space",
    "DetectCycle": "Iterative Floyd O(n) time | O(1) space",
    "MergeSortedLists": "Iterative O(n+m) time | O(1) space",
    "RemoveDuplicates": "Iterative O(n^2) time | O(1) space",
    "PartitionLinkedList": "Iterative O(n) time | O(1) space",
    "ReverseDoublyLinkedList": "Iterative O(n) time | O(1) space",
    "SortedDoublyInsertion": "Iterative O(n) time | O(1) space",
    "DeleteDoublyNode": "Iterative O(n) time | O(1) space",
    "PairSumLinkedList": "Iterative nested scan O(n^2) | O(1)",
    "FlattenMultilevelList": "Iterative explicit stack O(n) | O(n)",
    "RotateDoublyList": "Iterative split/reconnect O(n) | O(1)",
    "CircularCycleLength": "Iterative O(n) time | O(1) space",
    "SortedCircularInsertion": "Iterative O(n) time | O(1) space",
    "DeleteCircularNode": "Iterative known-node O(1) | O(1)",
    "SplitCircularList": "Iterative O(n) time | O(1) space",
    "Josephus": "Iterative recurrence O(n) | O(1)",
    "SortStack": "Iterative method varies | commonly O(n^2)",
    "ReverseStack": "Iterative auxiliary stack O(n) | O(n)",
    "PostfixEvalRecursive": "Iterative stack O(n) | O(n)",
    "BalancedParentheses": "Iterative stack O(n) | O(n)",
    "ReverseQueue": "Iterative stack/deque O(n) | O(n)",
    "EnqueueRecursive": "Iterative enqueue loop O(n) | O(1)",
    "InterleaveQueue": "Iterative O(n) time | O(n) temp",
    "GenerateBinaryNumbers": "Iterative O(n) | O(n) output",
    "BinarySearchSortedList": "Linked iterative midpoint O(n log n) | O(1)",
    "QuickSortLinkedList": "Iterative/merge sort O(n log n)",
    "MergeSortLinkedList": "Bottom-up merge O(n log n) | O(1)",
    "HeapSort": "Iterative heapify O(n log n) | O(1)",
    "RecursiveInsertionSort": "Iterative O(n^2) worst | O(1)",
}

base_cases = {
    "ReverseLinkedList": "head == NULL or head->next == NULL",
    "MiddleLinkedList": "fast == NULL or fast->next == NULL",
    "DetectCycle": "slow == fast; or fast/fast->next == NULL",
    "MergeSortedLists": "a == NULL or b == NULL",
    "RemoveDuplicates": "head == NULL or no matching value",
    "PartitionLinkedList": "current == NULL",
    "ReverseDoublyLinkedList": "node == NULL",
    "SortedDoublyInsertion": "empty or value before current",
    "DeleteDoublyNode": "empty or target found or current == NULL",
    "PairSumLinkedList": "one list exhausted",
    "FlattenMultilevelList": "node == NULL",
    "RotateDoublyList": "empty or k == 0",
    "CircularCycleLength": "cursor == original head",
    "SortedCircularInsertion": "empty or insertion point found",
    "DeleteCircularNode": "node == NULL or successor == NULL",
    "SplitCircularList": "empty or one node",
    "Josephus": "n == 1 returns 0",
    "SortStack": "stack is empty",
    "ReverseStack": "stack is empty",
    "PostfixEvalRecursive": "token is a number",
    "BalancedParentheses": "index == string length",
    "ReverseQueue": "queue is empty",
    "EnqueueRecursive": "input index == input size",
    "InterleaveQueue": "half collected or n <= 1",
    "GenerateBinaryNumbers": "count/n limit reached",
    "BinarySearchSortedList": "range empty or midpoint value == target",
    "QuickSortLinkedList": "list empty or one node",
    "MergeSortLinkedList": "list empty or one node",
    "HeapSort": "no child or child <= current",
    "RecursiveInsertionSort": "n <= 1",
}

def esc(text):
    return escape(str(text))

def wrap(text, max_chars=48):
    words = str(text).split()
    lines, line = [], ""
    for word in words:
        candidate = word if not line else line + " " + word
        if len(candidate) <= max_chars:
            line = candidate
        else:
            if line:
                lines.append(line)
            line = word
    if line:
        lines.append(line)
    return lines[:3]

def text_lines(x, y, lines, size=16, weight="normal", color="#111111"):
    parts = []
    for i, line in enumerate(lines):
        parts.append(
            f'<text x="{x}" y="{y+i*20}" font-size="{size}" '
            f'font-weight="{weight}" fill="{color}">{esc(line)}</text>'
        )
    return "".join(parts)

def box(x, y, w, h, title, lines, title_y=None):
    ty = y + 28 if title_y is None else title_y
    out = [
        f'<rect x="{x}" y="{y}" width="{w}" height="{h}" fill="white" '
        'stroke="#111111" stroke-width="3"/>',
        f'<text x="{x+16}" y="{ty}" font-size="18" font-weight="700" '
        f'fill="#111111">{esc(title)}</text>',
    ]
    ly = y + 58
    for line in lines:
        out.extend(text_lines(x+16, ly, wrap(line, 44), 15))
        ly += 38
    return "".join(out)

def node_chain(x, y, values, colors=False):
    parts = []
    gap = 62
    for i, value in enumerate(values):
        px = x + i * gap
        fill = "#dbe8ff" if colors else "#ffffff"
        parts.append(
            f'<rect x="{px}" y="{y}" width="46" height="46" fill="{fill}" '
            'stroke="#111111" stroke-width="2"/>'
        )
        parts.append(
            f'<text x="{px+23}" y="{y+29}" text-anchor="middle" '
            f'font-size="17" font-weight="700" fill="#111111">{esc(value)}</text>'
        )
        if i < len(values)-1:
            parts.append(
                f'<path d="M {px+46} {y+23} L {px+62} {y+23}" '
                'fill="none" stroke="#111111" stroke-width="3"/>'
            )
            parts.append(
                f'<path d="M {px+58} {y+19} L {px+62} {y+23} L {px+58} {y+27}" '
                'fill="none" stroke="#111111" stroke-width="2"/>'
            )
    return "".join(parts)

for number, (slug, title, function, input_text, frames,
             evolution, final_structure, before, output,
             complexity, edge) in enumerate(problems, 1):
    width, height = 1000, 760
    svg = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" '
        f'height="{height}" viewBox="0 0 {width} {height}">',
        '<rect width="100%" height="100%" fill="#fafafa"/>',
        f'<text x="24" y="42" font-size="30" font-weight="800" fill="#111111">'
        f'Lab 7.1 - Problem {number}</text>',
        f'<text x="24" y="78" font-size="20" font-weight="700" fill="#111111">'
        f'Function: {esc(title)}</text>',
        '<line x1="24" y1="98" x2="976" y2="98" '
        'stroke="#111111" stroke-width="3"/>',
        f'<text x="24" y="126" font-size="17" font-weight="700">'
        f'OPERATION: {esc(function)}</text>',
        f'<text x="24" y="156" font-size="16" fill="#111111">'
        f'<tspan font-weight="700">INPUT:</tspan> {esc(input_text)}</text>',
    ]

    # Call stack / heap evolution block
    svg.append('<rect x="24" y="178" width="952" height="250" '
               'fill="white" stroke="#111111" stroke-width="2"/>')
    svg.append('<text x="45" y="205" font-size="18" font-weight="700">'
               'CALL STACK</text>')
    svg.append('<line x1="310" y1="178" x2="310" y2="428" '
               'stroke="#111111" stroke-width="2"/>')
    svg.append('<text x="330" y="205" font-size="18" font-weight="700">'
               'HEAP / ADT EVOLUTION</text>')
    fy = 228
    for i, frame in enumerate(frames):
        svg.append(
            f'<text x="45" y="{fy+i*42}" font-size="15" font-family="monospace">'
            f'Frame {i+1}: {esc(frame)}</text>'
        )
    svg.append(text_lines(330, 238, wrap(evolution, 54), 15))
    svg.append(text_lines(330, 308, wrap(final_structure, 54), 16, "700"))

    # Divider
    svg.append('<line x1="24" y1="450" x2="976" y2="450" '
               'stroke="#111111" stroke-width="3"/>')

    # Four rubric boxes
    svg.append(box(24, 472, 452, 118, "BEFORE", [before]))
    svg.append(box(524, 472, 452, 118, "OUTPUT", [output]))
    svg.append(box(24, 610, 452, 118, "BIG-O ANALYSIS", [
        complexity,
        iterative_complexity[slug],
    ]))
    svg.append(box(524, 610, 452, 118, "BASE / EDGE CASES", [
        "Base: " + base_cases[slug],
        "Edge: " + edge,
    ]))

    svg.append('</svg>')
    (OUT / f"Problem{number:02d}_{slug}.svg").write_text(
        "".join(svg), encoding="utf-8"
    )

print(f"Generated {len(problems)} SVG files in {OUT}")
