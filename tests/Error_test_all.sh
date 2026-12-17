#!/usr/bin/env bash

GREEN='\033[1;32m'
RED='\033[1;31m'
CYAN='\033[1;36m'
NC='\033[0m'

echo -e "${CYAN}======================="
echo -e "EDGE_CASE"
echo -e "=======================${NC}"

TESTS=(
    "./my_radar Error_test/edge_cases/blank_lines.rdr"
    "./my_radar Error_test/edge_cases/empty.rdr"
    "./my_radar Error_test/edge_cases/foats.rdr"
    "./my_radar Error_test/edge_cases/huge_numbers.rdr"
    "./my_radar Error_test/edge_cases/negative_values.rdr"
    "./my_radar Error_test/edge_cases/no_final_newline.rdr"
    "./my_radar Error_test/edge_cases/only_aircraft.rdr"
    "./my_radar Error_test/edge_cases/only_towers.rdr"
    "./my_radar Error_test/edge_cases/out_of_window.rdr"
    "./my_radar Error_test/edge_cases/same_departure_arrival.rdr"
    "./my_radar Error_test/edge_cases/tabs_and_spaces.rdr"
    "./my_radar Error_test/edge_cases/zero_speed.rdr"
)

TESTS2=(
    "./my_radar Error_test/invalid/aircraft_extra_field.rdr"
    "./my_radar Error_test/invalid/binary_garbage.rdr"
    "./my_radar Error_test/invalid/letter_only.rdr"
    "./my_radar Error_test/invalid/lowercase_letter.rdr"
    "./my_radar Error_test/invalid/not_a_number.rdr"
    "./my_radar Error_test/invalid/number_with_letters.rdr"
    "./my_radar Error_test/invalid/tower_extra_field.rdr"
    "./my_radar Error_test/invalid/tower_missing_field.rdr"
    "./my_radar Error_test/invalid/unknown_letter.rdr"
)

for i in "${!TESTS[@]}"; do
    test_num=$((i + 1))
    ${TESTS[$i]}
    return="$?"

    echo ""
    echo ""
    if (( return == 84 )); then
        echo -e "${GREEN}=============="
        echo "test ${test_num} done"
        echo -e "==============${NC}"
    else
        echo -e "${RED}=============="
        echo "test ${test_num} fail"
        echo -e "==============${NC}"
    fi
done

echo -e "${CYAN}======================="
echo -e "INVALID"
echo -e "=======================${NC}"

for i in "${!TESTS2[@]}"; do
    test_num=$((i + 1))
    ${TESTS2[$i]}
    return="$?"

    echo ""
    echo ""
    if (( return == 84 )); then
        echo -e "${GREEN}=============="
        echo "test ${test_num} done"
        echo -e "==============${NC}"
    else
        echo -e "${RED}=============="
        echo "test ${test_num} fail"
        echo -e "==============${NC}"
    fi
done