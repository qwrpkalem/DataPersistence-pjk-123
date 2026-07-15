#pragma once
#include <filesystem>
#include <optional>
#include <vector>

#include "Item.h"

// Item에 대한 CRUD를 제공하고, 매 변경마다 JSON 파일에 즉시 반영해 영속성을 보장한다.
class ItemRepository {
public:
    explicit ItemRepository(std::filesystem::path filePath);

    Item Create(const std::string& name, const std::string& value);
    std::optional<Item> Read(int id) const;
    const std::vector<Item>& ReadAll() const;
    bool Update(int id, const std::string& name, const std::string& value);
    bool Delete(int id);

private:
    void Load();
    void Save() const;
    int NextId() const;

    std::filesystem::path m_filePath;
    std::vector<Item> m_items;
};
