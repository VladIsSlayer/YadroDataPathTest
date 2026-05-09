#pragma once

class ITape {
    public:
        virtual int read() = 0;

        virtual void write(int value) = 0;

        virtual void move_right() = 0;

        virtual void move_left() = 0;

        virtual void rewind() = 0;

        //проверка, достигли конца ленты
        virtual bool eof() const = 0;

        virtual ~ITape() = default;
};