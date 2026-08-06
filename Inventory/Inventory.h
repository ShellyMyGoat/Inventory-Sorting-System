/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : Inventory.h
Description : 'Inventory' doubly linked list header file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#pragma once
#include "Item.h"

#include <Windows.h>	// for windows api - open/save functionality
#include <ShObjIdl.h>	// used within windows api
#include <fstream>
#include <sstream>

class Inventory
{
private:
	Item* headItem;
	Item* tailItem;

	int itemCount;

	void ClearInventory();

	Item* CreateItemFromFile(const std::string& _txtLine, int _itemID);

	std::string GetLoadInventoryFilePath();
	std::string GetSaveInventoryFilePath();

public:
	Inventory();
	~Inventory();

	void InsertHead(Item* _item);
	void InsertHead(int _id, const std::string& _name, ItemType _itemType,
					float _price, int _quantity);
	void InsertTail(Item* _item);
	void InsertTail(int _id, const std::string& _name, ItemType _itemType,
					float _price, int _quantity);
	void InsertAtPosition(int _inventoryPosition, Item* _item);
	void InsertAtPosition(int _inventoryPosition, int _id,
							const std::string& _name,
							ItemType _itemType, float _price, int _quantity);

	void EraseHead();
	void EraseTail();
	void EraseAtPosition(int _inventoryPosition);

	void EraseItem(Item* _item);
	void EraseItem(int _id);
	void EraseItem(int _id, int _deleteAmount);
	void EraseItem(const std::string& _name);
	void EraseItem(const std::string& _name, int _deleteAmount);

	Item* GetHead() const;
	Item* GetTail() const;
	Item* GetItem(int _inventoryPosition);

	Item* FindItem(int _id);
	Item* FindItem(const std::string& _name);

	void EditItem(Item* _item, const std::string& _newName, ItemType _newItemType,
					float _newPrice, int _newQuantity);
	void EditItem(int _id, const std::string& _newName, ItemType _newItemType,
					float _newPrice, int _newQuantity);
	void EditItem(const std::string& _name, const std::string& _newName, ItemType _newItemType,
					float _newPrice, int _newQuantity);

	std::string ItemTypeToString(Item* _item);
	std::string ItemTypeToString(ItemType _itemType);
	ItemType StringToItemType(const std::string& _itemTypeString);

	bool LoadInventoryFile();
	bool SaveInventoryFile();

	void DisplayInventory() const;

	int GetItemCount() const;
};
