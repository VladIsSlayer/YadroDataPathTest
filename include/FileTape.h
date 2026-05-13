#pragma once

#include  "ITape.h"

#include <string>
#include <cstdint>
#include <cstddef>

//Реализация интерфейса ITape для работы с файлом

class FileTape final : public ITape {

    public:
        explicit FileTape(const std::string& filename);

        std::int32_t read() override;
        void write(std::int32_t value) override;
        void move_right() override;
        void move_left() override;
        void rewind() override;
        bool eof() const override;

    private:
        std::string path_;
        std::size_t length_ = 0;
        std::size_t position_ = 0;
};