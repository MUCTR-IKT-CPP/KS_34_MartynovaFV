#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <unordered_map>

/**
 * @brief Интерфейс, представляющий одну заметку.
 * 
 * Определяет контракт: любая заметка должна иметь идентификатор,
 * заголовок, тело и уметь управлять своими тегами.
 */
class INote{
    public:
        virtual int getId() const = 0;
        virtual const std::string& getHeading() const = 0;
        virtual const std::string& getBody() const = 0;
        virtual const std::vector<std::string>& getTags() const = 0;

        virtual bool hasTag(const std::string& tag) const = 0;
        virtual void addTag(const std::string& tag) = 0;
        virtual void removeTag(const std::string& tag) = 0;

        virtual ~INote() {};
};

/**
 * @brief Интерфейс репозитория заметок.
 * 
 * Задает контракт для хранилища: добавление, удаление, поиск по ID, 
 * поиск по тегу, массовая замена тега и получение всех заметок.
 */
class INoteRepo{
    public:
        virtual void addNote(std::shared_ptr<INote> note) = 0;
        virtual void removeNote(int id) = 0;
        virtual std::shared_ptr<INote> getNoteById(int id) const = 0;
        virtual std::vector<std::shared_ptr<INote>> getNotesByTag(const std::string& tag) const = 0;
        virtual void replaceTag(const std::string& oldTag, const std::string& newTag) = 0;
        virtual void addTagToNote(int id, const std::string& tag) = 0;
        virtual std::vector<std::shared_ptr<INote>> getAllNotes() const = 0;
        virtual ~INoteRepo() {};
};

class Note: public INote{
    private:
        int id_;
        std::string heading_;
        std::string body_;
        std::vector<std::string> tags_;
    public:
        Note(int id, const std::string& heading, const std::string& body, const std::vector<std::string>& tags)
        : id_(id), heading_(heading), body_(body), tags_(tags){}

        int getId() const override{ 
            return id_; 
        }
        const std::string& getHeading() const override{ 
            return heading_; 
        }
        const std::string& getBody() const override{ 
            return body_; 
        }
        const std::vector<std::string>& getTags() const override{ 
            return tags_; 
        }

        bool hasTag(const std::string& tag) const override{
        for(const auto& t : tags_){
            if(t == tag){
            return true;
            }
        }
        return false;
    }

    void addTag(const std::string& tag) override{
        if(!hasTag(tag)){
            tags_.push_back(tag);
        }
    }

    void removeTag(const std::string& tag) override{
        for(auto it = tags_.begin(); it != tags_.end(); ++it){
            if (*it == tag) {
                tags_.erase(it);
                return; 
            }
        }
    }
};

class NoteRepo: public INoteRepo{
    private:
        std::vector<std::shared_ptr<INote>> notes_;
        std::unordered_map<std::string, std::vector<int>> tag_index_;
    public:
        void addNote(std::shared_ptr<INote> note) override {
    
    if (getNoteById(note->getId()) != nullptr) {
        std::cout << "Error: Note with ID " << note->getId() << " already exists!" << std::endl;
        return; 
    }
    notes_.push_back(note);
    const std::vector<std::string>& note_tags = note->getTags();
    for(const std::string& tag: note_tags){
        tag_index_[tag].push_back(note->getId());
    }
    std::cout << "A note has been added." << std::endl; 
}
        std::shared_ptr<INote> getNoteById(int id) const override{
            for(const auto& note: notes_){
                if(note->getId() == id){
                    return note;
                }
            }
            return nullptr;
        }

        std::vector<std::shared_ptr<INote>> getNotesByTag(const std::string& tag) const override{
            std::vector<std::shared_ptr<INote>> result;
            auto it = tag_index_.find(tag);
                if(tag_index_.find(tag) == tag_index_.end()){ 
                    return result;
            }
            for(int id : it->second){
                auto note = getNoteById(id);
                if (note != nullptr) {
                    result.push_back(note);
                }
            }
            return result;
        }

        void removeNote(int id) override{
            for(auto it = notes_.begin(); it != notes_.end(); it++){
                if((*it)->getId() == id) {
                     const auto& note_tags = (*it)->getTags();
                      for(const std::string& tag : note_tags){
                        auto& ids = tag_index_[tag]; 
                        ids.erase(std::remove(ids.begin(), ids.end(), id), ids.end());
                    }
                    notes_.erase(it); 
                    return;
                }
            }
        }

        void replaceTag(const std::string& oldTag, const std::string& newTag) override {
            if (oldTag == newTag){
                return;
            }
        auto it = tag_index_.find(oldTag);
        if (it == tag_index_.end()){
        return;
        }
        std::vector<int> ids_to_move = it->second;
        for (int id : ids_to_move){
            auto note = getNoteById(id);
            if (note == nullptr){
                continue;
            }
        note->removeTag(oldTag);
        note->addTag(newTag); 
    
        auto& new_tag_ids = tag_index_[newTag];
        bool already_exists = false;
        for (int existing_id : new_tag_ids) {
            if (existing_id == id) {
                already_exists = true;
                break;
            }
        }
        if (!already_exists) {
            new_tag_ids.push_back(id);
        }
    }
    tag_index_.erase(oldTag);
}

void addTagToNote(int id, const std::string& tag) override {
    auto note = getNoteById(id);
    if (note == nullptr) {
        std::cout << "Note not found!" << std::endl;
        return;
    }
    
    if (!note->hasTag(tag)) {
        note->addTag(tag); 
        tag_index_[tag].push_back(id); 
        std::cout << "Tag added successfully." << std::endl;
    } else {
        std::cout << "This note already has this tag." << std::endl;
    }
}

std::vector<std::shared_ptr<INote>> getAllNotes() const override {
    return notes_;
}

};


class Notebook{
    private: 
        std::shared_ptr<INoteRepo> repo_;
        std::unordered_map<std::string, std::string> settings_;
    public:
        Notebook(std::shared_ptr<INoteRepo> repo) : repo_(repo){
    }
        std::shared_ptr<INoteRepo> getRepo() const{
        return repo_;
    }
        void setSetting(const std::string& key, const std::string& value) {
        settings_[key] = value;
    }
        std::string getSetting(const std::string& key) const {
        auto it = settings_.find(key);
        if (it != settings_.end()){
            return it->second;
        }
        return "";
    }
};

int main(){
    auto repo = std::make_shared<NoteRepo>();
    Notebook notebook(repo);
    int choice = 0;
    int choice_id;
    std::string choice_heading;
    std::string choice_body;
    std::string choice_tag;
    int search_id;
    std::string search_tag;
    int delete_id;
    std::string old_tag;
    std::string new_tag;
   while (choice != -1) {
        std::cout << "\n=========================\n";
        std::cout << "Show menu: \n" << std::endl;
        std::cout << "1 - Add note\n";
        std::cout << "2 - Find by ID\n";
        std::cout << "3 - Find by tag\n";
        std::cout << "4 - Delete the note\n";
        std::cout << "5 - Replace the tag\n";
        std::cout << "6 - Show all notes\n";
        std::cout << "7 - Add a tag to note\n";
        std::cout << "-1 - Exit\n";
        std::cin >> choice;
        if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input! Please enter a number." << std::endl;
        continue;
    }
        switch (choice) {
            case 1: {
                std::cout << "Write ID, title, text and tag: ";
                std::cin >> choice_id;
                std::cin >> choice_heading;
                std::cin.ignore(); 
                std::getline(std::cin, choice_body);
                std::cin >> choice_tag;
                std::vector<std::string> tags_vec = {choice_tag};
                auto new_note = std::make_shared<Note>(choice_id, choice_heading, choice_body, tags_vec);
                repo->addNote(new_note);
                break;
            }
            case 2: {
                std::cout << "Write ID ";
                std::cin >> search_id;
                auto found_note_by_id = repo->getNoteById(search_id);
                if(found_note_by_id == nullptr){
                    std::cout << "Note not found" << std::endl;
                }else{
                    std::cout << "ID: " << found_note_by_id->getId() << std::endl;
                    std::cout << "Heading: " << found_note_by_id->getHeading() << std::endl;
                    std::cout << "Body: " << found_note_by_id->getBody() << std::endl;
                    std::cout << "Tags: ";
                    for (const std::string& tag : found_note_by_id->getTags()) {
                        std::cout << tag << " ";
                    }
                    std::cout << std::endl; 
                }
                break;
            }
            case 3: {
                std::cout << "Write a tag: " << std::endl;
                std::cin >> search_tag;
                auto found_note_by_tag = repo->getNotesByTag(search_tag);
                if(found_note_by_tag.empty()){
                    std::cout << "Nothing found" << std::endl;
                }else{
                    for(auto& note: found_note_by_tag){
                        std::cout << "- " << note->getHeading() << std::endl;
                    }
                }
                break;
            }
            case 4: {
                std::cout << "Write the note ID " << std::endl;
                std::cin >> delete_id;
                repo->removeNote(delete_id);
                std::cout << "Note" << delete_id << "deleted" << std::endl;
                break;
            }
            case 5: {
                std::cout << "Write an old tag: ";
                std::cin >> old_tag;
                std::cout << "Write a new tag: ";
                std::cin >> new_tag;
                repo->replaceTag(old_tag, new_tag);
                std::cout << "The tag has been replaced";
                break;
            }
            case 6: {
                auto all_notes = repo->getAllNotes();
                if (all_notes.empty()) {
                    std::cout << "The notebook is empty." << std::endl;
                } else {
                    std::cout << "\n--- ALL NOTES ---\n";
                    for (const auto& note : all_notes) {
                        std::cout << "ID: " << note->getId();
                        std::cout << " Heading: " << note->getHeading();
                        std::cout << " Body: " << note->getBody();
                        std::cout << " Tags: ";
                        for (const auto& tag : note->getTags()) {
                            std::cout << tag << " ";
                        }
                        std::cout << "\n======================\n"; 
                    }
                } 
                break;
            }
            case 7: {
                int id;
                std::string tag;
                std::cout << "Enter note ID: ";
                std::cin >> id;
                std::cout << "Enter new tag: ";
                std::cin >> tag;
                repo->addTagToNote(id, tag);
                break;
            }
        }
    }
    return 0;
}
