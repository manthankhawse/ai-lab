% Facts (items)

item(apple).
item(banana).
item(mango).
item(carrot).
item(potato).
item(spinach).
item(tomato).
item(cucumber).

% Properties

taste(apple, sweet).
taste(banana, sweet).
taste(mango, sweet).
taste(tomato, sweet).
taste(cucumber, mild).

taste(carrot, mild).
taste(potato, mild).
taste(spinach, bitter).

has_seeds(apple).
has_seeds(mango).
has_seeds(tomato).
has_seeds(cucumber).

no_seeds(banana).

plant_part(carrot, root).
plant_part(potato, stem).
plant_part(spinach, leaf).
plant_part(apple, fruit).
plant_part(banana, fruit).
plant_part(mango, fruit).
plant_part(tomato, fruit).
plant_part(cucumber, fruit).

% Rules

fruit(X) :- plant_part(X, fruit).

vegetable(X) :- plant_part(X, root).
vegetable(X) :- plant_part(X, stem).
vegetable(X) :- plant_part(X, leaf).

sweet_fruit(X) :- fruit(X), taste(X, sweet).

root_vegetable(X) :- plant_part(X, root).
leafy_vegetable(X) :- plant_part(X, leaf).

% Special cases

culinary_vegetable(X) :- plant_part(X, fruit), \+ taste(X, sweet).