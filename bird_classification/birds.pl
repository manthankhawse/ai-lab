% Facts (basic properties)

has_feathers(sparrow).
has_feathers(eagle).
has_feathers(penguin).
has_feathers(ostrich).

flies(sparrow).
flies(eagle).

cannot_fly(penguin).
cannot_fly(ostrich).

swims(penguin).

lays_eggs(X) :- has_feathers(X).

% Classification rules

bird(X) :- has_feathers(X).

flying_bird(X) :- bird(X), flies(X).

flightless_bird(X) :- bird(X), cannot_fly(X).

water_bird(X) :- bird(X), swims(X).

% Specific bird types

raptor(X) :- bird(X), flies(X), X = eagle.

small_bird(X) :- bird(X), flies(X), X = sparrow.

aquatic_bird(X) :- water_bird(X).
