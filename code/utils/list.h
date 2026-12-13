# ifndef LIST_H
# define LIST_H

# include <cstddef>
# include <iostream>

template <typename T>
class List
{
private:
    size_t size = 0;
    size_t capacity = 1;
    T* data = new T[capacity];

    void reallocate(size_t extra)
    {
        T* newBlock = new T[size + extra];
        
        for(size_t i  = 0; i < size; i++)
            newBlock[i] = data[i];  // old data copied

        delete[] data;  // delete data at old address

        data = newBlock;

        capacity += extra;
    }

public:
    List() {}
    
    List(const List& toCopy) : size(toCopy.size), capacity(toCopy.capacity), data(new T[capacity])
    {
        for(size_t i = 0; i < size; i++)
            data[i] = toCopy.data[i];
        
    }

    List operator=(const List& toAssign)
    {
        if(this == &toAssign)
            return *this;

        delete[] data;

        size = toAssign.size;
        capacity = toAssign.capacity;
        
        data = new T[capacity];
        for(size_t i = 0; i < size; i++)
            data[i] = toAssign.data[i];
        
        return *this;
    }

    void add(const T& element)
    {
        if(size >= capacity)
            reallocate(1);
        
        data[size] = element;   // add new element on top
        
        size += 1;
        
        // FLAW: reallocates everytime a new max size is hit.
        // TODO: make some exponential rate of allocation
    }

    void pop(int index)
    {
        for(size_t i = index; i < size-1; i++)
        {   // basically from that index on, move the rest after it 1 slot behind.
            data[i] = data[i+1];    // this also leaves 1 extra slot at the end!
        }

        size--;
    }

    void remove(const T& element)
    {
        int index = -1;
        for(size_t i = 0; i < size; i++)
        {
            if(data[i] == element)
                index = i;
        }
        if(index >= 0)
            pop(index); // reduces size in pop()
    }

    T& get(int index)
    {
        return data[index];
    }

    size_t getSize()
    {
        return size;
    }


    // implicit calls

      // iterators
    T* begin()
    {
        return data;
    }

    T* end()
    {
        return data + size;
    }

    ~List()
    {
        delete[] data;
        // std::cout << "a list deleted." << std::endl;
    }
};

# endif