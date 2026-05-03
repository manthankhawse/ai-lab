:- dynamic known/2.

% --- Entry point ---
start :-
    retractall(known(_,_)),
    write('--- Disease Diagnosis System ---'), nl,
    ( diagnose(Disease) ->
        write('Possible Disease: '), write(Disease), nl
    ;
        write('No disease identified.'), nl
    ).

% --- Knowledge Base (Rules) ---

diagnose(flu) :-
    verify(fever),
    verify(cough),
    verify(body_ache).

diagnose(covid19) :-
    verify(fever),
    verify(cough),
    verify(loss_of_taste).

diagnose(malaria) :-
    verify(fever),
    verify(chills),
    verify(sweating).

diagnose(dengue) :-
    verify(fever),
    verify(headache),
    verify(joint_pain).

diagnose(common_cold) :-
    verify(sneezing),
    verify(runny_nose),
    verify(cough).

% --- Ask user / remember answers ---

verify(Symptom) :-
    known(Symptom, yes), !.
verify(Symptom) :-
    known(Symptom, no), !, fail.
verify(Symptom) :-
    write('Do you have '), write(Symptom), write('? (yes/no): '),
    read(Response),
    asserta(known(Symptom, Response)),
    Response = yes.