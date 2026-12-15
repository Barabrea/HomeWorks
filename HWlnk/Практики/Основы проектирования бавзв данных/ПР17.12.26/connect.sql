PRAGMA foreign_keys = ON;

CREATE TABLE users (
    id        INTEGER PRIMARY KEY,
    name      TEXT NOT NULL,
    login     TEXT NOT NULL UNIQUE,
    reg_date  TEXT NOT NULL
);

CREATE TABLE chats (
    id          INTEGER PRIMARY KEY,
    title       TEXT NOT NULL,
    type        TEXT NOT NULL CHECK (type IN ('Личный', 'Групповой')),
    created_by  INTEGER NOT NULL,
    FOREIGN KEY (created_by) REFERENCES users(id)
);

CREATE TABLE chat_members (
    chat_id  INTEGER NOT NULL,
    user_id  INTEGER NOT NULL,
    PRIMARY KEY (chat_id, user_id),
    FOREIGN KEY (chat_id) REFERENCES chats(id),
    FOREIGN KEY (user_id) REFERENCES users(id)
);

CREATE TABLE messages (
    id       INTEGER PRIMARY KEY,
    chat_id  INTEGER NOT NULL,
    user_id  INTEGER NOT NULL,
    text     TEXT NOT NULL,
    sent_at  TEXT NOT NULL,
    FOREIGN KEY (chat_id) REFERENCES chats(id),
    FOREIGN KEY (user_id) REFERENCES users(id)
);

-- Пользователи
INSERT INTO users (id, name, login, reg_date) VALUES
(1, 'Анна',   'anna_dev',         '2026-09-01'),
(2, 'Борис',  'boris228',         '2026-09-03'),
(3, 'Виктор', 'Victor_korneplod', '2026-09-05'),
(4, 'Дарья',  'daria_cpp',        '2026-09-10'),
(5, 'Егор',   'egor_sql',         '2026-09-12');

-- Чаты
INSERT INTO chats (id, title, type, created_by) VALUES
(101, 'Учебная группа', 'Групповой', 1),
(102, 'Проект',         'Групповой', 3),
(103, 'Личный чат',     'Личный',    2),
(104, 'Друзья',         'Групповой', 4);

-- Участники чатов
INSERT INTO chat_members (chat_id, user_id) VALUES
(101, 1), (101, 2), (101, 3),
(102, 1), (102, 3),
(103, 1), (103, 2),
(104, 4), (104, 5), (104, 1);

-- Сообщения
INSERT INTO messages (chat_id, user_id, text, sent_at) VALUES
(101, 1, 'Hello world!',             '2026-09-15 10:00:00'),
(101, 2, 'Hello RPO!',               '2026-09-15 10:01:00'),
(102, 3, 'Когда сдаем проект?',      '2026-09-16 12:00:00'),
(102, 1, 'В пятницу',                '2026-09-16 12:05:00'),
(103, 2, 'Ты сегодня свободна?',     '2026-09-17 18:30:00'),
(103, 1, 'Да',                       '2026-09-17 18:32:00'),
(104, 4, 'Всем привет!',             '2026-09-20 09:00:00'),
(104, 5, 'Привет, Даша!',            '2026-09-20 09:02:00'),
(104, 1, 'Кто идёт на пары?',        '2026-09-20 09:05:00'),
(104, 4, 'Я иду',                    '2026-09-20 09:06:00'),
(104, 5, 'И я',                      '2026-09-20 09:07:00');

-- Проверочные запросы

-- 1. Все зарегистрированные пользователи
SELECT id, name, login, reg_date FROM users;

-- 2. Все сообщения пользователя (Анна)
SELECT m.sent_at, c.title, m.text
FROM messages m
JOIN users u ON u.id = m.user_id
JOIN chats c ON c.id = m.chat_id
WHERE u.login = 'anna_dev';

-- 3. Участники чата 101
SELECT u.name, u.login
FROM chat_members cm
JOIN users u ON u.id = cm.user_id
WHERE cm.chat_id = 101;

-- 4. Сообщения чата 104 по времени отправки
SELECT m.sent_at, u.name, m.text
FROM messages m
JOIN users u ON u.id = m.user_id
WHERE m.chat_id = 104
ORDER BY m.sent_at;

-- 5. Количество сообщений в каждом чате
SELECT c.id, c.title, COUNT(m.id) AS messages_count
FROM chats c
LEFT JOIN messages m ON m.chat_id = c.id
GROUP BY c.id, c.title;
