#pragma once

#include  "ITape.h"

#include <string>

class FileTape final : public ITape {

    public:
        explicit FileTape(const std::string& filename);

        int read() override;
        void write(int value) override;
        void move_right() override;
        void move_left() override;
        void rewind() override;
        bool eof() const override;

    private:
        std::string path_;
};