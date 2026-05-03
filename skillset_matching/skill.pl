% --- Knowledge Base (job requirements) ---

job(software_engineer).
job(data_scientist).
job(web_developer).
job(network_engineer).

requires(software_engineer, programming).
requires(software_engineer, algorithms).
requires(software_engineer, data_structures).

requires(data_scientist, statistics).
requires(data_scientist, programming).
requires(data_scientist, machine_learning).

requires(web_developer, html).
requires(web_developer, css).
requires(web_developer, javascript).

requires(network_engineer, networking).
requires(network_engineer, security).
requires(network_engineer, protocols).

% --- Dynamic predicate to store user skills ---
:- dynamic has/1.

% --- Ask user about skills ---
ask(Skill) :-
    write('Do you have skill: '), write(Skill), write('? (yes/no): '),
    read(Response),
    Response = yes.

% --- Check if user has a skill ---
check(Skill) :-
    has(Skill), !.
check(Skill) :-
    ask(Skill),
    assertz(has(Skill)).
check(_) :-
    fail.

% --- Job matching rule ---
match(Job) :-
    job(Job),
    forall(requires(Job, Skill), check(Skill)).

% --- Start expert system ---
start :-
    retractall(has(_)),
    write('--- Skillset Job Matching System ---'), nl,
    ( match(Job) ->
        write('Recommended Job: '), write(Job), nl
    ;
        write('No suitable job found.'), nl
    ).