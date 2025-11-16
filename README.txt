Execution instructions:
1. g++ main.cpp -o main
2. ./main Dictionary.txt

Alternative execution method:
1. make
    this handles compilation and execution at the same time




Program about:

The program is passed a list of 5000 of the most common words in the Dictionary.txt file

The program will determine closeness by number of edits required until passed in word is
the same as a dictionary word
The edits are defined in 4 categories
    1. inserts - characters needed to be inserted
    2. removes - characters needed to be removed
    3. swaps - characters needed to be swapped places with each other
    4. replace - characters needed to be replaced with other characters
The program will conduct as many edits in each of these categories until the word matches
with the dictionary word
Dictionary words that require the least number of edits are the words that considered candidates

The program uses hash tables in two ways. The first way is related to the autocorrect algorithm.
Because the autocorrect algorithm requires both the user input and a dictionary word to determine
closeness, the program must have a list of dictionary words to compare to the user input. 
It determines this list by words that are plus or minus 2 letters from the user input.
The hashmap creates its tables by size of the word.

The second hash table is related to searching for words that share the same two letters.
The hash table takes in an int. The int is calculated with a hash function defined blow:
    first_letter * 26 + second_letter
where first_letter and second_letter are letters represented in their int form (a=0, p=15, etc.)
This makes getting lists of words that share the same 2 letters very quick.

Finally, the program is split in two methods. The first method follows all the instructions as layed 
out in the Assignment 8 description. This is the one to grade.
The second method is a version I added. Since the dictionary is very large, there will be cases where 
the best word cannot be narrowed down to one. That's why the second method gives a list of autocorrect
candidates, which I think is more concise. 



