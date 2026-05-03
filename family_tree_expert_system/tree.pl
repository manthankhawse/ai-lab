% --- Facts (family relationships) ---

male(john).
male(paul).
male(mike).
male(tom).

female(mary).
female(lisa).
female(susan).
female(anna).

parent(john, paul).
parent(mary, paul).

parent(john, lisa).
parent(mary, lisa).

parent(paul, mike).
parent(susan, mike).

parent(lisa, tom).
parent(anna, tom).

% --- Rules (relationships) ---

father(X,Y) :- parent(X,Y), male(X).
mother(X,Y) :- parent(X,Y), female(X).

sibling(X,Y) :- parent(P,X), parent(P,Y), X \= Y.

brother(X,Y) :- sibling(X,Y), male(X).
sister(X,Y) :- sibling(X,Y), female(X).

grandparent(X,Y) :- parent(X,Z), parent(Z,Y).
grandfather(X,Y) :- grandparent(X,Y), male(X).
grandmother(X,Y) :- grandparent(X,Y), female(X).

uncle(X,Y) :- brother(X,P), parent(P,Y).
aunt(X,Y) :- sister(X,P), parent(P,Y).

ancestor(X,Y) :- parent(X,Y).
ancestor(X,Y) :- parent(X,Z), ancestor(Z,Y).

% --- Expert System Interface ---

start :-
    write('--- Family Tree Expert System ---'), nl,
    menu.

menu :-
    write('1. Find Father'), nl,
    write('2. Find Mother'), nl,
    write('3. Find Siblings'), nl,
    write('4. Find Grandparent'), nl,
    write('5. Find Uncle'), nl,
    write('6. Find Ancestor'), nl,
    write('Enter choice: '),
    read(Choice),
    process(Choice).

process(1) :-
    write('Enter child: '), read(C),
    (father(F,C) -> write(F) ; write('Not found')), nl.

process(2) :-
    write('Enter child: '), read(C),
    (mother(M,C) -> write(M) ; write('Not found')), nl.

process(3) :-
    write('Enter person: '), read(P),
    (sibling(S,P) -> write(S) ; write('No sibling')), nl.

process(4) :-
    write('Enter person: '), read(P),
    (grandparent(G,P) -> write(G) ; write('Not found')), nl.

process(5) :-
    write('Enter person: '), read(P),
    (uncle(U,P) -> write(U) ; write('Not found')), nl.

process(6) :-
    write('Enter person: '), read(P),
    (ancestor(A,P) -> write(A) ; write('Not found')), nl.

process(_) :-
    write('Invalid choice'), nl.