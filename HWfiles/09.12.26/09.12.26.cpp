#include <iostream>
#include "sqlite/sqlite3.h" // Подключаемая библиотека sqlite

void PrintResult(int result)
{
    if (result == SQLITE_EMPTY)
    {
        std::cout << "БД пуста (SQLITE_EMPTY)!" << std::endl;
    }
    else if (result == SQLITE_ERROR)
    {
        std::cout << "Обычная ошибка (SQLITE_ERROR)!" << std::endl;
    }
    else
    {
        std::cout << "Другая ошибка, код: " << result << std::endl;
    }
}

void ShowStudents(sqlite3* db)
{
    sqlite3_stmt* stmt = nullptr;
    int result = sqlite3_prepare_v2
    (
        db,
        "SELECT id, name, age FROM students ORDER BY id;",
        -1,
        &stmt,
        nullptr
    );
    if (result != SQLITE_OK)
    {
        PrintResult(result);
        return;
    }

    int count = 0;

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        std::cout << "Id: " << id << ". Имя: " << name << ". Возраст: " << age << std::endl;
        count++;
    }

    if (result != SQLITE_DONE)
    {
        PrintResult(result);
    }
    else if (count == 0)
    {
        PrintResult(SQLITE_EMPTY);
    }

    sqlite3_finalize(stmt);
}

bool TryExecuteSQL(sqlite3* db, const char* sql)
{
    int result = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
    if (result != SQLITE_OK)
    {
        PrintResult(result);
        return false;
    }
    return true;
}

int main()
{
    setlocale(LC_ALL, "Ru");

    sqlite3* db = nullptr;
    int result = sqlite3_open("students.db", &db);
    if (result != SQLITE_OK)
    {
        PrintResult(result);
        sqlite3_close(db);
        return 1;
    }
    std::cout << "БД открыта!" << std::endl;

    const char* sql =
        "CREATE TABLE if not exists students ("
        "id INTEGER PRIMARY KEY,"
        "name TEXT NOT NULL,"
        "age INTEGER NOT NULL CHECK(age >= 0));";
    TryExecuteSQL(db, sql);

    ShowStudents(db);

    sqlite3_close(db);
}