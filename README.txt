g++ -std=c++17 tests.cpp -o tests
./tests

UnitTest++: g++ -std=c++17 unit_tests.cpp -lUnitTest++ -o unit_tests
./unit_tests

Doxygen: doxygen Doxyfile
cd docs/latex && make
