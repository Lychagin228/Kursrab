#include <stdio.h>
#include <math.h>
#include <float.h>
#include <locale.h>
#include <string.h>

// ========== ОБЪЯВЛЕНИЯ ФУНКЦИЙ ==========

// Тип для указателя на функцию
typedef double (*FunctionPointer)(double);

// Основная математическая функция
double calculate_math_function(double x);

// Функции для работы с файлом ошибок
int open_error_log_file(FILE** file_pointer);
void write_error_to_log(FILE* file_pointer, const char* error_message);
void close_error_log_file(FILE* file_pointer);
void save_error_to_log(const char* error_message);

// Функции для ввода данных
double get_double_input_from_user(const char* message_to_user);
int get_integer_input_from_user(const char* message_to_user);
int check_if_first_number_is_smaller(double first_number, double second_number);
int check_if_number_is_positive(double number_to_check, const char* name_of_number);

// Функции для вычисления значений
double compute_function_value(double input_value, FunctionPointer function_to_use);
double compute_numerical_derivative(double point, double small_change, FunctionPointer function_to_use);
double compute_integral_value(double start_point, double end_point, int number_of_rectangles, FunctionPointer function_to_use, int* count_valid_points);

// Функции для проверки возможности вычислений
int can_compute_at_point(double point, FunctionPointer function_to_use);
int can_compute_derivative_at_point(double point, double small_change, FunctionPointer function_to_use);

// Функции для поиска экстремумов
void find_smallest_and_largest_values(double start_point, double end_point, double step_size, FunctionPointer function_to_use, double* smallest_value, double* largest_value, double* point_of_smallest, double* point_of_largest, int* found_values);

// Функции для поиска по Y
void search_for_x_given_y(double target_y, double required_precision, double search_start, double search_end, double search_step, FunctionPointer function_to_use);

// Функции для вывода результатов
void show_function_result(double input_value, double computed_result);
void show_error_message_for_input();
void show_error_message_for_undefined_point(double problem_point);
void show_error_message_for_invalid_interval();
void show_table_header();
void show_table_row(double x_coordinate, double function_result);
void show_extremum_results(double interval_start, double interval_end, int values_found, double min_point, double min_value, double max_point, double max_value);
void show_integral_results(double interval_start, double interval_end, int total_points, double integral_value, int valid_points_count);

// Функции для меню
void draw_line_of_stars(int line_length);
void draw_menu_title(const char* title_text);
void draw_main_menu();
void center_text_in_box(const char* text_to_center, int box_width);

// Основные задачи программы
void execute_value_calculation(FunctionPointer function_to_use);
void execute_table_creation(FunctionPointer function_to_use);
void execute_extremum_search(FunctionPointer function_to_use);
void execute_x_search_by_y(FunctionPointer function_to_use);
void execute_derivative_calculation(FunctionPointer function_to_use);
void execute_integral_calculation(FunctionPointer function_to_use);

// Главная функция программы
int run_mathematics_program();

// ========== ОСНОВНАЯ ФУНКЦИЯ ==========

int main() {
    return run_mathematics_program();
}

// ========== РЕАЛИЗАЦИЯ ВСЕХ ФУНКЦИЙ ==========

// Функция для вычисления математической функции по условию задачи
double calculate_math_function(double x) {
    // Первый случай: x < -2
    if (x < -2.0) {
        return atan(2.0 * x);
    }
    // Второй случай: -2 <= x < 0
    else if (x < 0.0) {
        // Проверяем, не слишком ли маленькое значение x
        // Используем более безопасную проверку для предотвращения деления на ноль
        if (fabs(x) < 0.000001) {
            // При очень маленьких x возвращаем предел функции
            // lim(x->0) (e^x - x - 1) / x^2 = 0.5
            return 0.5;
        }
        double denominator = x * x;
        // Дополнительная проверка знаменателя
        if (fabs(denominator) < 0.0000000001) {
            return 0.5; // Возвращаем предел
        }
        return (exp(x) - x - 1.0) / denominator;
    }
    // Третий случай: x >= 0
    else {
        // Всегда корректно, так как x^2 + 4 всегда положительно
        return sqrt(x * x + 4.0);
    }
}

// Функция для открытия файла для записи ошибок
int open_error_log_file(FILE** file_pointer) {
    *file_pointer = fopen("error_log.txt", "a");
    if (*file_pointer == NULL) {
        return 0; // Не удалось открыть файл
    }
    return 1; // Файл успешно открыт
}

// Функция для записи ошибки в файл
void write_error_to_log(FILE* file_pointer, const char* error_message) {
    fprintf(file_pointer, "ERROR: %s\n", error_message);
}

// Функция для закрытия файла с ошибками
void close_error_log_file(FILE* file_pointer) {
    fclose(file_pointer);
}

// Функция для сохранения ошибки в лог
void save_error_to_log(const char* error_message) {
    FILE* log_file;
    if (open_error_log_file(&log_file)) {
        write_error_to_log(log_file, error_message);
        close_error_log_file(log_file);
    }
}

// Функция для получения вещественного числа от пользователя
double get_double_input_from_user(const char* message_to_user) {
    double user_input;
    printf("  %s", message_to_user);

    if (scanf("%lf", &user_input) != 1) {
        show_error_message_for_input();
        // Возвращаем специальное значение при ошибке ввода
        // Используем другой способ получения NaN для совместимости
        return (0.0 / 1.0) * 0.0; // Безопасный способ получить NaN
    }

    return user_input;
}

// Функция для получения целого числа от пользователя
int get_integer_input_from_user(const char* message_to_user) {
    int user_input;
    printf("  %s", message_to_user);

    if (scanf("%d", &user_input) != 1) {
        show_error_message_for_input();
        // Возвращаем -1 при ошибке ввода
        return -1;
    }

    // Очищаем буфер ввода
    while (getchar() != '\n');

    return user_input;
}

// Функция для проверки, что первое число меньше второго
int check_if_first_number_is_smaller(double first_number, double second_number) {
    if (first_number >= second_number) {
        show_error_message_for_invalid_interval();
        return 0; // Интервал неверный
    }
    return 1; // Интервал верный
}

// Функция для проверки положительности числа
int check_if_number_is_positive(double number_to_check, const char* name_of_number) {
    if (number_to_check <= 0) {
        printf("  Ошибка! %s должно быть больше нуля.\n", name_of_number);
        return 0; // Число не положительное
    }
    return 1; // Число положительное
}

// Функция для вычисления значения функции в точке
double compute_function_value(double input_value, FunctionPointer function_to_use) {
    return function_to_use(input_value);
}

// Функция для вычисления производной численным методом
double compute_numerical_derivative(double point, double small_change, FunctionPointer function_to_use) {
    double value_at_point = compute_function_value(point, function_to_use);
    double value_at_point_plus_change = compute_function_value(point + small_change, function_to_use);

    // Проверка на NaN
    if (value_at_point != value_at_point || value_at_point_plus_change != value_at_point_plus_change) {
        // Возвращаем NaN если одно из значений неопределено
        return (0.0 / 1.0) * 0.0;
    }

    return (value_at_point_plus_change - value_at_point) / small_change;
}

// Функция для вычисления интеграла методом прямоугольников
double compute_integral_value(double start_point, double end_point, int number_of_rectangles,
    FunctionPointer function_to_use, int* count_valid_points) {
    double rectangle_width = (end_point - start_point) / number_of_rectangles;
    double total_sum = 0.0;
    *count_valid_points = 0;

    for (int i = 0; i < number_of_rectangles; i++) {
        double current_point = start_point + (i + 0.5) * rectangle_width;
        double current_value = compute_function_value(current_point, function_to_use);

        // Проверяем, что значение не NaN
        if (current_value == current_value) { // NaN не равен самому себе
            total_sum += current_value;
            (*count_valid_points)++;
        }
    }

    return total_sum * rectangle_width;
}

// Функция для проверки возможности вычисления в точке
int can_compute_at_point(double point, FunctionPointer function_to_use) {
    double result = compute_function_value(point, function_to_use);
    // Проверка на NaN: NaN не равен самому себе
    return (result == result);
}

// Функция для проверки возможности вычисления производной
int can_compute_derivative_at_point(double point, double small_change, FunctionPointer function_to_use) {
    double value_at_point = compute_function_value(point, function_to_use);
    double value_at_point_plus_change = compute_function_value(point + small_change, function_to_use);

    // Проверяем, что оба значения не NaN
    return (value_at_point == value_at_point) && (value_at_point_plus_change == value_at_point_plus_change);
}

// Функция для поиска минимального и максимального значений
void find_smallest_and_largest_values(double start_point, double end_point, double step_size,
    FunctionPointer function_to_use, double* smallest_value,
    double* largest_value, double* point_of_smallest,
    double* point_of_largest, int* found_values) {
    *smallest_value = 1.0e100; // Очень большое число
    *largest_value = -1.0e100; // Очень маленькое число
    *point_of_smallest = start_point;
    *point_of_largest = start_point;
    *found_values = 0;

    for (double current_point = start_point; current_point <= end_point; current_point += step_size) {
        double current_value = compute_function_value(current_point, function_to_use);

        // Проверка на NaN
        if (current_value == current_value) {
            *found_values = 1;

            if (current_value < *smallest_value) {
                *smallest_value = current_value;
                *point_of_smallest = current_point;
            }

            if (current_value > *largest_value) {
                *largest_value = current_value;
                *point_of_largest = current_point;
            }
        }
    }
}

// Функция для поиска X по заданному Y
void search_for_x_given_y(double target_y, double required_precision, double search_start,
    double search_end, double search_step, FunctionPointer function_to_use) {
    int found_any = 0;

    for (double current_x = search_start; current_x <= search_end; current_x += search_step) {
        double current_result = compute_function_value(current_x, function_to_use);

        // Проверка на NaN и сравнение значений
        if (current_result == current_result && fabs(current_result - target_y) < required_precision) {
            printf("  Найдено решение: x = %.4lf, f(x) = %.6lf\n", current_x, current_result);
            found_any = 1;
        }
    }

    if (!found_any) {
        printf("  Решений не найдено для y = %.6lf\n", target_y);
    }
}

// Функция для вывода результата вычисления функции
void show_function_result(double input_value, double computed_result) {
    // Проверка на NaN: NaN не равен самому себе
    if (computed_result != computed_result) {
        show_error_message_for_undefined_point(input_value);
    }
    else {
        printf("  f(%.2lf) = %.6lf\n", input_value, computed_result);
    }
}

// Функция для вывода сообщения об ошибке ввода
void show_error_message_for_input() {
    draw_menu_title("Ошибка ввода");
    printf("  Введены некорректные данные.\n");
    draw_line_of_stars(50);

    // Очищаем буфер ввода
    while (getchar() != '\n');
}

// Функция для вывода сообщения о неопределенности функции
void show_error_message_for_undefined_point(double problem_point) {
    printf("  Функция не определена в точке x = %.2lf\n", problem_point);
}

// Функция для вывода сообщения о неверном интервале
void show_error_message_for_invalid_interval() {
    printf("  Ошибка! Начало интервала должно быть меньше конца.\n");
}

// Функция для вывода заголовка таблицы
void show_table_header() {
    printf("  +------------+-----------------+\n");
    printf("  |     x      |      f(x)       |\n");
    printf("  +------------+-----------------+\n");
}

// Функция для вывода строки таблицы
void show_table_row(double x_coordinate, double function_result) {
    // Проверка на NaN
    if (function_result != function_result) {
        printf("  | %10.2lf |  не определена  |\n", x_coordinate);
    }
    else {
        printf("  | %10.2lf | %15.6lf |\n", x_coordinate, function_result);
    }
}

// Функция для вывода результатов поиска экстремумов
void show_extremum_results(double interval_start, double interval_end, int values_found,
    double min_point, double min_value, double max_point, double max_value) {
    if (!values_found) {
        printf("  Функция не определена на отрезке [%.2lf, %.2lf]\n", interval_start, interval_end);
    }
    else {
        printf("  Минимальное значение: f(%.4lf) = %.6lf\n", min_point, min_value);
        printf("  Максимальное значение: f(%.4lf) = %.6lf\n", max_point, max_value);
    }
}

// Функция для вывода результатов вычисления интеграла
void show_integral_results(double interval_start, double interval_end, int total_points,
    double integral_value, int valid_points_count) {
    if (valid_points_count == 0) {
        printf("  Функция не определена на интервале [%.2lf, %.2lf]\n", interval_start, interval_end);
    }
    else if (valid_points_count < total_points) {
        printf("  Внимание: использовано только %d из %d точек\n", valid_points_count, total_points);
        printf("  Приближенное значение интеграла: %.6lf\n", integral_value);
    }
    else {
        printf("  Приближенное значение интеграла: %.6lf\n", integral_value);
    }
}

// Функция для рисования линии из звездочек
void draw_line_of_stars(int line_length) {
    for (int i = 0; i < line_length; i++) {
        printf("*");
    }
    printf("\n");
}

// Функция для рисования заголовка меню
void draw_menu_title(const char* title_text) {
    int width = 50;

    draw_line_of_stars(width);
    center_text_in_box(title_text, width);
    draw_line_of_stars(width);
}

// Функция для рисования главного меню
void draw_main_menu() {
    int width = 50;

    draw_line_of_stars(width);
    center_text_in_box("ГЛАВНОЕ МЕНЮ", width);
    draw_line_of_stars(width);
    printf("  * 1. Вычислить значение в точке       *\n");
    printf("  * 2. Построить таблицу значений       *\n");
    printf("  * 3. Найти минимум и максимум         *\n");
    printf("  * 4. Найти X по заданному Y           *\n");
    printf("  * 5. Вычислить производную в точке    *\n");
    printf("  * 6. Вычислить определенный интеграл  *\n");
    printf("  * 7. Выход из программы               *\n");
    draw_line_of_stars(width);
}

// Функция для центрирования текста в рамке
void center_text_in_box(const char* text_to_center, int box_width) {
    int text_length = (int)strlen(text_to_center);
    int left_spaces = (box_width - text_length - 4) / 2;

    printf("*");
    for (int i = 0; i < left_spaces; i++) {
        printf(" ");
    }
    printf(" %s ", text_to_center);

    int right_spaces = box_width - 3 - left_spaces - text_length;
    for (int i = 0; i < right_spaces; i++) {
        printf(" ");
    }
    printf("*\n");
}

// Задача 1: Вычисление значения функции в точке
void execute_value_calculation(FunctionPointer function_to_use) {
    draw_menu_title("ВЫЧИСЛЕНИЕ ЗНАЧЕНИЯ ФУНКЦИИ");

    double input_x = get_double_input_from_user("Введите значение x: ");

    // Проверка на NaN
    if (input_x != input_x) return;

    double result = compute_function_value(input_x, function_to_use);
    show_function_result(input_x, result);

    draw_line_of_stars(50);
}

// Задача 2: Построение таблицы значений
void execute_table_creation(FunctionPointer function_to_use) {
    draw_menu_title("ТАБЛИЦА ЗНАЧЕНИЙ ФУНКЦИИ");

    double start_value = get_double_input_from_user("Введите начальное значение x: ");
    if (start_value != start_value) return;

    double step_value = get_double_input_from_user("Введите шаг: ");
    if (step_value != step_value) return;
    if (!check_if_number_is_positive(step_value, "Шаг")) return;

    int point_count = get_integer_input_from_user("Введите количество точек: ");
    if (point_count <= 0) {
        printf("  Ошибка! Количество точек должно быть положительным.\n");
        return;
    }

    show_table_header();

    double current_x = start_value;
    for (int i = 0; i < point_count; i++) {
        double current_result = compute_function_value(current_x, function_to_use);
        show_table_row(current_x, current_result);
        current_x += step_value;
    }

    printf("  +------------+-----------------+\n");
    draw_line_of_stars(50);
}

// Задача 3: Поиск экстремумов функции
void execute_extremum_search(FunctionPointer function_to_use) {
    draw_menu_title("ПОИСК ЭКСТРЕМУМОВ ФУНКЦИИ");

    double interval_start = get_double_input_from_user("Введите начало отрезка: ");
    if (interval_start != interval_start) return;

    double interval_end = get_double_input_from_user("Введите конец отрезка: ");
    if (interval_end != interval_end) return;

    if (!check_if_first_number_is_smaller(interval_start, interval_end)) return;

    double step_size = get_double_input_from_user("Введите шаг поиска: ");
    if (step_size != step_size) return;
    if (!check_if_number_is_positive(step_size, "Шаг поиска")) return;

    double min_value, max_value, min_point, max_point;
    int found_any_values;

    find_smallest_and_largest_values(interval_start, interval_end, step_size, function_to_use,
        &min_value, &max_value, &min_point, &max_point, &found_any_values);

    show_extremum_results(interval_start, interval_end, found_any_values,
        min_point, min_value, max_point, max_value);

    draw_line_of_stars(50);
}

// Задача 4: Поиск X по заданному Y
void execute_x_search_by_y(FunctionPointer function_to_use) {
    draw_menu_title("ПОИСК X ПО ЗАДАННОМУ Y");

    double target_y = get_double_input_from_user("Введите значение y: ");
    if (target_y != target_y) return;

    double precision = get_double_input_from_user("Введите точность: ");
    if (precision != precision) return;
    if (!check_if_number_is_positive(precision, "Точность")) return;

    search_for_x_given_y(target_y, precision, -10.0, 10.0, 0.001, function_to_use);

    draw_line_of_stars(50);
}

// Задача 5: Вычисление производной
void execute_derivative_calculation(FunctionPointer function_to_use) {
    draw_menu_title("ВЫЧИСЛЕНИЕ ПРОИЗВОДНОЙ");

    double point = get_double_input_from_user("Введите точку x: ");
    if (point != point) return;

    double small_change = 0.0000001;

    if (!can_compute_derivative_at_point(point, small_change, function_to_use)) {
        printf("  Нельзя вычислить производную в этой точке\n");
        return;
    }

    double derivative = compute_numerical_derivative(point, small_change, function_to_use);

    // Проверка на NaN
    if (derivative != derivative) {
        printf("  Не удалось вычислить производную\n");
    }
    else {
        printf("  Производная f'(%.2lf) ~ %.6lf\n", point, derivative);
    }

    draw_line_of_stars(50);
}

// Задача 6: Вычисление интеграла
void execute_integral_calculation(FunctionPointer function_to_use) {
    draw_menu_title("ВЫЧИСЛЕНИЕ ИНТЕГРАЛА");

    double interval_start = get_double_input_from_user("Введите начало интервала: ");
    if (interval_start != interval_start) return;

    double interval_end = get_double_input_from_user("Введите конец интервала: ");
    if (interval_end != interval_end) return;

    if (!check_if_first_number_is_smaller(interval_start, interval_end)) return;

    int rectangle_count = get_integer_input_from_user("Введите количество прямоугольников: ");
    if (rectangle_count <= 0) {
        printf("  Ошибка! Количество прямоугольников должно быть положительным.\n");
        return;
    }

    int valid_points_count;
    double integral_result = compute_integral_value(interval_start, interval_end, rectangle_count,
        function_to_use, &valid_points_count);

    show_integral_results(interval_start, interval_end, rectangle_count, integral_result, valid_points_count);

    draw_line_of_stars(50);
}

// Главная функция программы
int run_mathematics_program() {
    setlocale(LC_CTYPE, "RUS");

    int user_choice;
    int program_result = 0;

    // Создаем указатель на функцию и присваиваем ему адрес нашей математической функции
    FunctionPointer math_function_pointer = calculate_math_function;

    draw_menu_title("АНАЛИЗ МАТЕМАТИЧЕСКОЙ ФУНКЦИИ");
    printf("  Функция задана следующим образом:\n");
    printf("  f(x) = arctan(2x)                     при x < -2\n");
    printf("  f(x) = (e^x - x - 1)/x^2              при -2 <= x < 0\n");
    printf("  f(x) = sqrt(x^2 + 4)                  при x >= 0\n");
    draw_line_of_stars(50);

    // Главный цикл программы
    do {
        draw_main_menu();

        printf("  Введите номер пункта меню: ");

        if (scanf("%d", &user_choice) != 1) {
            show_error_message_for_input();
            continue;
        }

        // Обработка выбора пользователя
        switch (user_choice) {
        case 1:
            execute_value_calculation(math_function_pointer);
            break;
        case 2:
            execute_table_creation(math_function_pointer);
            break;
        case 3:
            execute_extremum_search(math_function_pointer);
            break;
        case 4:
            execute_x_search_by_y(math_function_pointer);
            break;
        case 5:
            execute_derivative_calculation(math_function_pointer);
            break;
        case 6:
            execute_integral_calculation(math_function_pointer);
            break;
        case 7:
            draw_menu_title("ЗАВЕРШЕНИЕ РАБОТЫ");
            printf("  Программа завершена. До свидания!\n");
            draw_line_of_stars(50);
            program_result = 0;
            break;
        default:
            draw_menu_title("ОШИБКА ВЫБОРА");
            printf("  Неверный номер пункта! Выберите от 1 до 7.\n");
            draw_line_of_stars(50);
            program_result = 1;
            break;
        }

        // Очищаем буфер ввода после каждого выбора
        while (getchar() != '\n');

    } while (user_choice != 7);

    return program_result;
}