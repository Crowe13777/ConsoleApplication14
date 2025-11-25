#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <random>
#include <vector>
#include <iomanip>

// Структура глобальных объектов синхронизации
std::mutex console_mutex;
const std::string progress_bar = "▓";

void draw(int thread_id, int total_iterations)
{
    auto start_time = std::chrono::high_resolution_clock::now();

    for (int i = 0; i <= total_iterations; ++i)
    {
        // Задерживаем выполнение на случайное время от 10 до 100 миллисекунд
        std::this_thread::sleep_for(std::chrono::milliseconds((rand() % 90 + 10)));

        // Захватываем мьютекс перед доступом к консоли
        std::lock_guard<std::mutex> lock(console_mutex);

        // Перемещаем курсор в нужную позицию (номер строки соответствует номеру потока)
        std::cout << "\033[" << thread_id + 1 << ";1H"; // ANSI-код перемещения курсора

        // Отображаем номер потока и идентификатор
        std::cout << "Поток #" << thread_id << ", ID: " << std::hex << std::setw(8) << std::setfill('0') << std::this_thread::get_id() << std::dec << ": ";

        // Выводим заполненный участок прогрес бара
        std::cout << std::string(i * progress_bar.size(), '=');

        // Оставляем пустое пространство для незавершённого участка
        if (i != total_iterations)
            std::cout << '>';

        // Возвращаемся обратно к началу строки, чтобы очистить её при следующем обновлении
        std::cout.flush(); // Обеспечиваем немедленный вывод
    }

    // Завершаем вычисления и записываем конечное время
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();

    // Ещё раз блокируем консоль и выводим итоговую строку
    std::lock_guard<std::mutex> final_lock(console_mutex);
    std::cout << "\033[" << thread_id + 1 << ";1H"; // Переместимся назад
    std::cout << "Поток #" << thread_id << ", ID: " << std::hex << std::setw(8) << std::setfill('0') << std::this_thread::get_id()
        << std::dec << ": Выполнено за " << duration << " мс\n";
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(nullptr)); // Инициализация генератора случайных чисел

    const int num_threads = 5;     // Количество потоков
    const int iterations_per_thread = 50;   // Длина расчётов (количество символов)

    std::vector<std::thread> threads(num_threads); // Создаем массив потоков

    // Запускаем потоки
    for (int i = 0; i < num_threads; ++i)
    {
        threads[i] = std::thread(draw, i, iterations_per_thread);
    }

    // Ждём завершения всех потоков
    for (auto& t : threads)
    {
        t.join();
    }

    return 0;
}