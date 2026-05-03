% Facts (vehicles)

vehicle(car).
vehicle(bus).
vehicle(bike).
vehicle(truck).
vehicle(boat).
vehicle(airplane).

% Properties

wheels(car,4).
wheels(bus,6).
wheels(bike,2).
wheels(truck,8).

engine(car,petrol).
engine(bus,diesel).
engine(bike,petrol).
engine(truck,diesel).
engine(boat,diesel).
engine(airplane,jet).

medium(car,land).
medium(bus,land).
medium(bike,land).
medium(truck,land).
medium(boat,water).
medium(airplane,air).

usage(car,passenger).
usage(bus,passenger).
usage(bike,passenger).
usage(truck,goods).
usage(boat,goods).
usage(airplane,passenger).

% Rules (classification)

land_vehicle(X) :- medium(X,land).
water_vehicle(X) :- medium(X,water).
air_vehicle(X) :- medium(X,air).

passenger_vehicle(X) :- usage(X,passenger).
goods_vehicle(X) :- usage(X,goods).

two_wheeler(X) :- wheels(X,2).
four_wheeler(X) :- wheels(X,4).
heavy_vehicle(X) :- wheels(X,N), N >= 6.

petrol_vehicle(X) :- engine(X,petrol).
diesel_vehicle(X) :- engine(X,diesel).

% Combined classifications

public_transport(X) :- passenger_vehicle(X), heavy_vehicle(X).