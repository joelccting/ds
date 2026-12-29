Name: Joel CC Ting

Class ID: 414410068

Brief description: 
  prob1.c : Problem 1. Huffman Encoding
    This program implements Huffman Encoding in three main steps. 
    
    First, it counts the occurrences of each printable ASCII character in the input string 
    and inserts all distinct characters into a min-heap.

    Next, to build the Huffman tree, it repeatedly pops the two highest-priority nodes 
    (smallest occurrence count, breaking ties by smaller ASCII value) and merges them 
    under a new parent node—placing the higher-priority node as the left child and 
    the lower-priority node as the right child. The parent node stores the summed frequency 
    and the minimum ASCII value of both subtrees, and is pushed back into the min-heap 
    until only the root node remains.
    
    Finally, the program traverses the tree (0 for left, 1 for right) to generate each character's 
    code—assigning "0" directly if there is only one distinct character—and outputs 
    the code table in ascending ASCII order (printing space as <space>) followed 
    by the encoded binary string.

  prob2.c : Problem 2. Huffman Decoding
  prob3.c : Problem 3. Huffman Code Table Validation

Other issues: None

