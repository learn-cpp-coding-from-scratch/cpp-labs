# Задача stack-expressions
# TASK - префикс имён целей (например, lab-10-task-01), его задаёт CMakeLists.txt лабораторной

# Шаблоны стеков и StackFactory целиком в заголовочных файлах; в библиотеке - обычные функции
# классов ExpressionCalculator и Program
add_library(${TASK}-lib
    src/expression_calculator.cpp
    src/program.cpp
)
target_include_directories(${TASK}-lib PUBLIC include)

# Программа
add_executable(${TASK}_stack-expressions src/stack_expressions_main.cpp)
target_link_libraries(${TASK}_stack-expressions PRIVATE ${TASK}-lib)
# Программа - в build/bin/${TASK}/, рядом с ней - копия папки data/ задачи (cmake/TaskData.cmake)
add_task_data(${TASK}_stack-expressions)

# Открытые тесты
add_executable(${TASK}-tests
    tests/open/stack_test.cpp
    tests/open/expression_calculator_test.cpp
    tests/open/program_test.cpp
)
target_link_libraries(${TASK}-tests PRIVATE ${TASK}-lib GTest::gtest_main)
# Тесты читают файл данных задачи прямо из её папки data/
target_compile_definitions(${TASK}-tests PRIVATE TASK_DATA_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}/data")
# В тестах числа-ожидания - не «магические»: clang-tidy для тестов отключён
set_target_properties(${TASK}-tests PROPERTIES CXX_CLANG_TIDY "")
# TIMEOUT: тест с зациклившейся функцией останавливается через 10 секунд, а не через 25 минут
gtest_discover_tests(${TASK}-tests TEST_PREFIX "${TASK}.open." PROPERTIES TIMEOUT 10)

# Часть 6* (по желанию): решение и его открытые тесты подключаются, только если студент создал
# src/expression_interpreter.cpp. CONFIGURE_DEPENDS: новый файл подхватывается при следующей сборке,
# CMake перезапускается сам. Имена файлов и интерфейс заданы в условии задачи
file(GLOB _interpreter CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/expression_interpreter.cpp)
if(_interpreter)
    target_sources(${TASK}-lib PRIVATE ${_interpreter})
    add_executable(${TASK}-tests-interpreter tests/open/expression_interpreter_test.cpp)
    target_link_libraries(${TASK}-tests-interpreter PRIVATE ${TASK}-lib GTest::gtest_main)
    set_target_properties(${TASK}-tests-interpreter PROPERTIES CXX_CLANG_TIDY "")
    gtest_discover_tests(${TASK}-tests-interpreter TEST_PREFIX "${TASK}.open." PROPERTIES TIMEOUT 10)
endif()

# Опыт 2 «Доступ снаружи»: файл с попытками, которые не должны компилироваться. Цель не входит
# в обычную сборку (EXCLUDE_FROM_ALL), собирается только по имени:
#     cmake --build --preset debug --target ${TASK}-access-experiment
# OBJECT - только компиляция, без компоновки: функции опыта никто не вызывает
add_library(${TASK}-access-experiment OBJECT EXCLUDE_FROM_ALL experiments/access.cpp)
target_link_libraries(${TASK}-access-experiment PRIVATE ${TASK}-lib)
# Нужны только сообщения компилятора об ошибках доступа: замечания clang-tidy их бы заслонили
set_target_properties(${TASK}-access-experiment PROPERTIES CXX_CLANG_TIDY "")
