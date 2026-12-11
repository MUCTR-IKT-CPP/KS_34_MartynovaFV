#include <iostream>
#include <unordered_map>
#include <string>
#include <exception>

/**
 * @brief Класс, представляющий товар на складе.
 * 
 * Содержит уникальный идентификатор, название, количество на складе и цену.
 */
class Item{
    public:
        std::string unique_id;
        std::string name;
        int quantity_in_stock;
        double price;

        Item(const std::string& id, std::string name_, int quantity, double price_): 
        unique_id(id), name(name_), quantity_in_stock(quantity), price(price_){}
};

/**
 * @brief Базовый интерфейс для всех исключений склада.
 * 
 * Наследуется от std::exception. Задает контракт для классов-ошибок,
 * требуя реализации метода what() для возврата текста ошибки.
 */
class WarehouseException: public std::exception{
    public:
        virtual const char* what() const noexcept = 0;
        virtual ~WarehouseException() = default;
};

/**
 * @brief Исключение: Товар не найден.
 * 
 * Выбрасывается при попытке удалить, обновить или получить информацию
 * о товаре, которого нет на складе.
 */
class ItemNotFoundError: public WarehouseException{
    private:
        std::string error_id;
        std::string error_message;
    public:
      ItemNotFoundError(const std::string& id): error_id(id){
        error_message = "Item with that ID " + error_id + " is not found";
      }  
      const char* what() const noexcept override{
        return error_message.c_str();
      }
      
      const std::string& getId()const{ 
        return error_id; 
    }
};

/**
 * @brief Исключение: Недостаточно товара на складе.
 * 
 * Выбрасывается при попытке списать со склада больше товара, чем есть в наличии.
 * Хранит ID товара, запрошенное количество и текущее количество на складе.
 */
class InsufficientQuantityError: public WarehouseException{
    private:
        std::string id;
        int requested;
        int available;
        std::string error_message2;
    public:
        InsufficientQuantityError(const std::string& id, int requested_quantity, int current_quantity):
        id(id), requested(requested_quantity), available(current_quantity){
            error_message2 = "Item with ID: " + id + " with current quantity " + std::to_string(available) + " and requested quatity " + std::to_string(requested) + " is impossible";
        }
        const char* what() const noexcept override{
            return error_message2.c_str();
        }
        
        const std::string& getId()const{ 
            return id; 
        }
        int getRequested()const{ 
            return requested;
        }
        int getAvailable()const{ 
            return available;
        }
};

/**
 * @brief Исключение: Отрицательное значение.
 * 
 * Выбрасывается при попытке установить отрицательное значение для
 * количества товара или его цены.
 */
class NegativeValueError: public WarehouseException{
    public:
        const char* what() const noexcept override{
            return("Quatity and price must be > 0");
        }
};

/**
 * @brief Исключение: Товар уже существует.
 * 
 * Выбрасывается при попытке добавить на склад товар с ID, который уже занят.
 */
    class ItemAlreadyExistsError: public WarehouseException{
    private:
        std::string id;
        std::string error_massege3;
    public:
        ItemAlreadyExistsError(const std::string& exists_id): id(exists_id){
            error_massege3 = "ID: " + id + " is already exists";
        }
        const char* what() const noexcept override{
            return error_massege3.c_str();
        }
};

/**
 * @brief Класс, управляющий виртуальным складом.
 * 
 * Использует std::unordered_map для хранения товаров, где ключом является
 * уникальный ID товара. Предоставляет методы для добавления, удаления,
 * обновления и поиска товаров.
 */
class Warehouse{
    private:
        std::unordered_map<std::string, Item> goods;
    public:
        void addItem(const Item& new_item){
            if(new_item.price < 0.0 || new_item.quantity_in_stock < 0){
                throw NegativeValueError();
        }   
            auto it = goods.find(new_item.unique_id);
                if(it == goods.end()){
                    goods.insert({new_item.unique_id, new_item});
                }else{
                    throw ItemAlreadyExistsError(new_item.unique_id);
                }
            }
        void removeItem(const std::string& id){
            auto it_del = goods.find(id);
            if(it_del == goods.end()){
                throw ItemNotFoundError(id);
            }else{
                goods.erase(it_del);
            }
        }
        void updateQuantity(const std::string& id, int new_quantity){
            if(new_quantity < 0){
                throw NegativeValueError();
            }else{
                auto it_qua = goods.find(id);
                if(it_qua == goods.end()){
                    throw ItemNotFoundError(id);
                }
                it_qua->second.quantity_in_stock = new_quantity;
                }
            }
        void updatePrice(const std::string& id, double new_price){
            if(new_price < 0.0){
                throw NegativeValueError();
            }
            auto it = goods.find(id);
                if(it == goods.end()){
                    throw ItemNotFoundError(id);
            }
            it->second.price = new_price;
            }
        void removeQuantity(const std::string& id, int quantity){
            auto it_sel_item = goods.find(id);
            if(it_sel_item == goods.end()){
                throw ItemNotFoundError(id);
            }else{
                if(quantity < 0){
                    throw NegativeValueError();
                }
                if(quantity > it_sel_item->second.quantity_in_stock){
                    throw InsufficientQuantityError(id, quantity, it_sel_item->second.quantity_in_stock);
                }else{
                    it_sel_item->second.quantity_in_stock -= quantity;
                }
            }
        }

        Item getItemInfo(const std::string& id) const{
            auto it_info = goods.find(id);
            if(it_info == goods.end()){
                throw ItemNotFoundError(id);
            }else{
                return it_info->second;
                }
            }
        };

int main(){
    Warehouse my_warehouse;
    Item p1{"1", "apple", 2, 254.4};
    Item p2{"2", "tomato", 4, 50.5};
    Item p3{"3", "potato", 8, 67.7};
    
    my_warehouse.addItem(p1);
    my_warehouse.addItem(p2);
    my_warehouse.addItem(p3);
    std::cout << "Items added successfully!\n";
    my_warehouse.removeQuantity("1", 1);
    std::cout << "Function selling: good was removed" << std::endl;
    my_warehouse.removeItem("3");
    std::cout << "Item 3 removed.\n";
    my_warehouse.updateQuantity("1", 256);
    std::cout << "Quantity was updated!";
    Item info = my_warehouse.getItemInfo("1");
    std::cout << "ID: " 
        << info.unique_id 
        << ", Name: " 
        << info.name 
        << ", Quatity in stock: "
        << info.quantity_in_stock 
        << ", Price: " 
        << info.price << std::endl;
    std::cout << "Info was getted!";
    std::cout << "\n\n==========Proving that errors work==========" << std::endl;
    try{
        std::cout << "1. Trying to add duplicate item (ID 1):\n";
        my_warehouse.addItem(p1);
    }catch(const ItemAlreadyExistsError& e){
        std::cerr << "Caught exception: " << e.what() << "\n"<< std::endl;
    }
    try{
        std::cout << "2. Trying to remove non-existent item (ID 5):\n";
        my_warehouse.removeItem("5");
    }catch(const ItemNotFoundError& e){
        std::cerr << "Caught exception: " << e.what() << " (Missing ID: " << e.getId() << ")" << "\n"<< std::endl;
    }
    try{
        std::cout << "3. Trying to set negative quantity (-6):\n";
        my_warehouse.updateQuantity("3", -6);
    }catch(const NegativeValueError& e){
        std::cerr << "Caught exception: " << e.what() << "\n"<< std::endl;
    }
    try{
        std::cout << "4. Trying to write impossible id (16):\n";
        my_warehouse.updateQuantity("16", 25);
    }catch(const ItemNotFoundError& e){
        std::cerr << "Caught exception: " << e.what() << "\n"<< std::endl;
    }
    try{
        std::cout << "5. Trying to set negative price (-50.0):\n";
        my_warehouse.updatePrice("1", -50.0);
    }catch(const NegativeValueError& e){
        std::cerr << "Caught exception: " << e.what() << "\n"<< std::endl;
    }
    try{
        std::cout << "6. Trying to sell more than available (100000 of ID 1):\n";
        my_warehouse.removeQuantity("1", 100000);
    }catch(const InsufficientQuantityError& e){
        std::cerr << "Caught exception: " << e.what() 
          << "\n [ID: " << e.getId() 
          << ", Requested: " << e.getRequested() 
          << ", Available: " << e.getAvailable() << "]" << "\n"<< std::endl;
    }
    try{
        std::cout << "7. Trying to get info of non-existent item (ID 16):\n";
        my_warehouse.getItemInfo("16");
    }catch(const ItemNotFoundError& e){
        std::cerr << "Caught exception: " << e.what() << "\n"<< std::endl;
    }
    catch (...){
    std::cerr << "Any exception: " << std::endl;
    }
}