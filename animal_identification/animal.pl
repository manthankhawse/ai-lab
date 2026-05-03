:- dynamic known/2.

% --- Entry point ---
start :-
    retractall(known(_,_)),
    write('--- Animal Identification System ---'), nl,
    identify(Animal),
    write('The animal is: '), write(Animal), nl.

% --- Knowledge Base (Rules) ---

identify(tiger) :-
    mammal,
    carnivore,
    has_stripes.

identify(lion) :-
    mammal,
    carnivore,
    has_mane.

identify(elephant) :-
    mammal,
    herbivore,
    has_trunk.

identify(giraffe) :-
    mammal,
    herbivore,
    has_long_neck.

identify(eagle) :-
    bird,
    flies,
    has_sharp_vision.

identify(penguin) :-
    bird,
    cannot_fly,
    swims.

% --- Classification Rules ---

mammal :- verify(has_hair).
mammal :- verify(gives_milk).

bird :- verify(has_feathers).

carnivore :- verify(eats_meat).
herbivore :- verify(eats_plants).

% --- Feature Checks ---

has_stripes :- verify(has_stripes).
has_mane :- verify(has_mane).
has_trunk :- verify(has_trunk).
has_long_neck :- verify(has_long_neck).
has_sharp_vision :- verify(has_sharp_vision).
flies :- verify(flies).
cannot_fly :- verify(cannot_fly).
swims :- verify(swims).

% --- Ask user ---

verify(Symptom) :-
    known(Symptom, yes), !.
verify(Symptom) :-
    known(Symptom, no), !, fail.
verify(Symptom) :-
    write('Does the animal have '), write(Symptom), write('? (yes/no): '),
    read(Response),
    asserta(known(Symptom, Response)),
    Response = yes.