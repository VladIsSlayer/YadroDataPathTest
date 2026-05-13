#pragma once

#include <cstdint>

//Интерфейс для работы с лентой

class ITape {
    public:
        virtual std::int32_t read() = 0;

        virtual void write(std::int32_t value) = 0;

        virtual void move_right() = 0;

        virtual void move_left() = 0;

        virtual void rewind() = 0;

        //проверка, достигли конца ленты
        virtual bool eof() const = 0;

        virtual ~ITape() = default;
};