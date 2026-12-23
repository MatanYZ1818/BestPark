#pragma once

class Visitor
{
    friend class Park; // Registers and owns visitors.
    friend class Ride; // Manages queue membership.

private:
    const int id;
    char* name = nullptr;
    int age;
    float heightCm;
    int balance;
    bool canSwim;
    bool inQueue = false;

    // Validation stays private. Only the balance operators change funds after registration.
    void setName(const char* name);
    void setAge(int age);
    void setHeight(float heightCm);
    void setBalance(int balance);

    Visitor(int id, const char* name, int age, float heightCm,
            bool canSwim, int balance);
    ~Visitor();

public:
    Visitor(const Visitor&) = delete;
    Visitor& operator=(const Visitor&) = delete;

    int getId() const;
    const char* getName() const;
    int getAge() const;
    float getHeightCm() const;
    int getBalance() const;
    bool getCanSwim() const;
    bool isInQueue() const;

    // Whole agorot. Negative amounts, overdrafts and overflow throw before mutation.
    Visitor& operator+=(int amount);
    Visitor& operator-=(int amount);
    bool operator>=(int amount) const;
    bool operator==(const Visitor& other) const; // Duplicate ID check at registration.
};
