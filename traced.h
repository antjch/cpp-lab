
#pragma once

class Traced {
public:
    Traced();
    explicit Traced(int value);
    Traced(const Traced& other);
    Traced(Traced&& other) noexcept;
    Traced& operator=(const Traced& other);
    Traced& operator=(Traced&& other) noexcept;
    ~Traced();

    int value() const;
    int id() const;
    bool moved_from() const;

private:
    int value_ = 0;
    int id_ = 0;
    bool moved_from_ = false;

    static int next_id_;
};
