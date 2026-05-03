:- dynamic known/2.

% --- Entry point ---
start :-
    retractall(known(_,_)),
    write('--- Sentiment Analysis System ---'), nl,
    write('Enter sentence as a list (e.g. [i,am,happy]): '),
    read(Sentence),
    sentiment(Sentence, Result),
    write('Sentiment: '), write(Result), nl.

% --- Knowledge Base (keywords) ---

positive_word(happy).
positive_word(good).
positive_word(great).
positive_word(excellent).
positive_word(love).

negative_word(sad).
negative_word(bad).
negative_word(terrible).
negative_word(hate).
negative_word(worst).

% --- Count occurrences ---

count_pos([], 0).
count_pos([H|T], Count) :-
    positive_word(H),
    count_pos(T, C),
    Count is C + 1.
count_pos([H|T], Count) :-
    \+ positive_word(H),
    count_pos(T, Count).

count_neg([], 0).
count_neg([H|T], Count) :-
    negative_word(H),
    count_neg(T, C),
    Count is C + 1.
count_neg([H|T], Count) :-
    \+ negative_word(H),
    count_neg(T, Count).

% --- Sentiment Rules ---

sentiment(Sentence, positive) :-
    count_pos(Sentence, P),
    count_neg(Sentence, N),
    P > N.

sentiment(Sentence, negative) :-
    count_pos(Sentence, P),
    count_neg(Sentence, N),
    N > P.

sentiment(Sentence, neutral) :-
    count_pos(Sentence, P),
    count_neg(Sentence, N),
    P =:= N.