/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : Inventory.cpp
Description : 'Inventory' doubly linked list definitions .cpp file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#include "Inventory.h"
#include "StringFormatter.h"

#include <iostream>

Inventory::Inventory() : headItem(nullptr), tailItem(nullptr), itemCount(0)
{}

Inventory::~Inventory()
{
	ClearInventory();
	std::cout << "Inventory memory cleared!\n";
}


void Inventory::ClearInventory()
{
	Item* deleteItem = headItem;

	while (deleteItem != nullptr)
	{
		Item* nextItem = deleteItem->GetNextItem();
		delete deleteItem;
		deleteItem = nextItem;
	}

	headItem = nullptr;
	tailItem = nullptr;
	itemCount = 0;
}

Item* Inventory::CreateItemFromFile(const std::string& _txtLine, int _itemID)
{
	if (StringFormatter::TrimString(_txtLine).empty())
	{
		std::cout << "Cannot create item from empty line...\n";
		return nullptr;
	}

	std::string delimiter = " // ";
	size_t sectionStart = 0;
	size_t sectionEnd = 0;
	std::string itemData[4] = { "", "", "", "" };
	int itemDataIndex = 0;

	while (itemDataIndex < 3)
	{
		// Find next delimiter section within line (" // ") *--
		sectionEnd = _txtLine.find(delimiter, sectionStart);

		// IF no more delimiters found (last data section) break out of loop *--
		if (sectionEnd == std::string::npos)
		{
			break;
		}

		// Create sub-string containing item data value (name, type, price) *--
		itemData[itemDataIndex] = StringFormatter::TrimString
		(
			_txtLine.substr(sectionStart, sectionEnd - sectionStart)
		);

		// Move start position of sub-string to start after delimiter *--
		sectionStart = sectionEnd + delimiter.size();
		itemDataIndex++;
	}

	// Get last data value within line (quantity) *--
	itemData[itemDataIndex] = StringFormatter::TrimString
	(
		_txtLine.substr(sectionStart, std::string::npos)
	);

	// Convert sub=strings to item variable's data types *--
	std::string itemName = itemData[0];
	std::string normalizedItemType = StringFormatter::NormalizeString(itemData[1]);
	ItemType itemType = StringToItemType(normalizedItemType);
	float itemPrice = std::stof(itemData[2]);
	int itemQuantity = std::stoi(itemData[3]);

	// Create item with values from file passed in *--
	Item* item = new Item
	(
		_itemID,
		itemName,
		itemType,
		itemPrice,
		itemQuantity
	);

	return item;
}

std::string Inventory::GetLoadInventoryFilePath()
{
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	std::string inventoryFilePath = "";

	if (SUCCEEDED(hr))
	{
		IFileOpenDialog* pFileOpen;

		// Initialize object *--
		hr = CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_ALL,
			IID_IFileOpenDialog, reinterpret_cast<void**>(&pFileOpen));

		// Create array of 'COMDLG_FILTERSPEC' struct *--
		// { L"Visual Filter Name", L"*Image File Save Type; *Image File Show Type"...}
		const COMDLG_FILTERSPEC fileTypes[] =
		{
			{ L"TXT File", L"*.txt" }
		};

		// Set filtered save file types for user to choose from *--
		pFileOpen->SetFileTypes(ARRAYSIZE(fileTypes), fileTypes);
		pFileOpen->SetDefaultExtension(L"txt");
		pFileOpen->SetFileTypeIndex(0);

		if (SUCCEEDED(hr))
		{
			hr = pFileOpen->Show(NULL);

			// Get file name from dialog box *--
			if (SUCCEEDED(hr))
			{
				IShellItem* pItem;
				hr = pFileOpen->GetResult(&pItem);

				if (SUCCEEDED(hr))
				{
					PWSTR pszFilePath;
					hr = pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath);

					if (SUCCEEDED(hr))
					{
						/*
						Both 'PWSTR' and 'std::wstring' use the char type 'wchar_t'

						It's converted from 'PWSTR' (which is just a pointer to 'wchar_t' array)
						to 'std::wstring' as they both use char type 'wchar_t'

						Then the 'std::wstring' is truncated from 2-byte sized 'wchar_t' to
						1-byte 'char' with the two '.begin()' and '.end()' functions returning
						positions for the wide string to be iterated over and this truncation
						process to take place.

						In the end, it returns an array of 1-byte 'char' that become a regular
						'std::string'
						*/

						std::wstring wideStringFilePath(pszFilePath);
						inventoryFilePath = std::string(wideStringFilePath.begin(), wideStringFilePath.end());

						CoTaskMemFree(pszFilePath);
					}
					pItem->Release();
				}
			}
			pFileOpen->Release();
		}
		CoUninitialize();
	}

	return inventoryFilePath;
}

std::string Inventory::GetSaveInventoryFilePath()
{
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

	std::string inventoryFilePath = "";

	if (SUCCEEDED(hr))
	{
		IFileSaveDialog* pFileSave;

		// Initialize object *--
		hr = CoCreateInstance(CLSID_FileSaveDialog, NULL, CLSCTX_ALL,
			IID_IFileSaveDialog, reinterpret_cast<void**>(&pFileSave));

		// Create array of 'COMDLG_FILTERSPEC' struct *--
		// { L"Visual Filter Name", L"*Image File Save Type; *Image File Show Type"...}
		const COMDLG_FILTERSPEC fileTypes[] =
		{
			{ L"TXT File", L"*.txt" }
		};

		// Set filtered save file types for user to choose from *--
		pFileSave->SetFileTypes(ARRAYSIZE(fileTypes), fileTypes);
		pFileSave->SetDefaultExtension(L"png");
		pFileSave->SetFileTypeIndex(0);

		if (SUCCEEDED(hr))
		{
			hr = pFileSave->Show(NULL);

			// Get file name from dialog box *--
			if (SUCCEEDED(hr))
			{
				IShellItem* pItem;
				hr = pFileSave->GetResult(&pItem);

				if (SUCCEEDED(hr))
				{
					PWSTR pszFilePath;
					hr = pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath);

					if (SUCCEEDED(hr))
					{
						/*
						Both 'PWSTR' and 'std::wstring' use the char type 'wchar_t'

						It's converted from 'PWSTR' (which is just a pointer to 'wchar_t' array)
						to 'std::wstring' as they both use char type 'wchar_t'

						Then the 'std::wstring' is truncated from 2-byte sized 'wchar_t' to
						1-byte 'char' with the two '.begin()' and '.end()' functions returning
						positions for the wide string to be iterated over and this truncation
						process to take place.

						In the end, it returns an array of 1-byte 'char' that become a regular
						'std::string'
						*/

						std::wstring wideStringFilePath(pszFilePath);
						inventoryFilePath = std::string(wideStringFilePath.begin(), wideStringFilePath.end());

						CoTaskMemFree(pszFilePath);
					}
					pItem->Release();
				}
			}
			pFileSave->Release();
		}
		CoUninitialize();
	}

	return inventoryFilePath;
}


void Inventory::InsertHead(Item* _item)
{
	// Insert new item to the top of the inventory *--
	_item->SetNextItem(headItem);
	_item->SetPrevItem(nullptr);

	// IF headItem exists, set its prev item to _item *--
	if (headItem != nullptr) { headItem->SetPrevItem(_item); }

	// THEN make headItem equal the _item as it is now the
	// first item in the inventory *--
	headItem = _item;
	itemCount++;

	if (itemCount == 1) { tailItem = headItem; }
}

void Inventory::InsertHead(int _id, const std::string& _name, ItemType _itemType,
							float _price, int _quantity)
{
	Item* newItem = new Item(_id, _name, _itemType, _price, _quantity);

	// Insert new item to the top of the inventory *--
	InsertHead(newItem);
}

void Inventory::InsertTail(Item* _item)
{
	// Insert new item to the bottom of the inventory *--
	_item->SetPrevItem(tailItem);
	_item->SetNextItem(nullptr);

	// IF tailItem exists, set its next item to _item *--
	if (tailItem != nullptr) { tailItem->SetNextItem(_item); }

	// THEN make tailItem equal the _item as it is now the
	// last item in the inventory *--
	tailItem = _item;
	itemCount++;

	if (itemCount == 1) { headItem = tailItem; }
}

void Inventory::InsertTail(int _id, const std::string& _name, ItemType _itemType,
							float _price, int _quantity)
{
	Item* newItem = new Item(_id, _name, _itemType, _price, _quantity);

	// Insert new item to the bottom of the inventory *--
	InsertTail(newItem);
}

void Inventory::InsertAtPosition(int _inventoryPosition, Item* _item)
{
	int trueInventoryPosition = _inventoryPosition - 1;

	if (trueInventoryPosition < 0 || trueInventoryPosition > itemCount)
	{
		// THROW ERROR, POSITION SPECIFIED IS HIGHER THAN CURRENT NO.
		// OF ITEMS IN INVENTORY *--
		throw "Error: Position must be between 1 and the total item count + 1.";
	}

	if (trueInventoryPosition == 0 || itemCount == 0)
	{
		InsertHead(_item);
	}
	else if (trueInventoryPosition == itemCount)
	{
		InsertTail(_item);
	}
	else
	{
		// Set 'newItem' previtem, and push back all items to the
		// right of it, down the inventory *--
		Item* nextItem = GetItem(_inventoryPosition);
		Item* prevItem = nextItem->GetPrevItem();

		_item->SetPrevItem(prevItem);
		_item->SetNextItem(nextItem);

		prevItem->SetNextItem(_item);
		nextItem->SetPrevItem(_item);

		itemCount++;
	}
}

void Inventory::InsertAtPosition(int _inventoryPosition, int _id,
									const std::string& _name,
									ItemType _itemType, float _price,
									int _quantity)
{
	// Insert new item into specified position within the inventory *--
	Item* newItem = new Item(_id, _name, _itemType, _price, _quantity);
	InsertAtPosition(_inventoryPosition, newItem);
}


void Inventory::EraseHead()
{
	if (headItem != nullptr)
	{
		Item* tempHeadItem = headItem;
		headItem = headItem->GetNextItem();

		// IF the next item in the list after the head
		// does not exist (list is now empty)*--
		if (headItem == nullptr)
		{
			tailItem = headItem;
		}
		else
		{
			headItem->SetPrevItem(nullptr);
		}

		itemCount--;

		// Free memory from old, deleted 'headItem' *--
		delete tempHeadItem;
		tempHeadItem = nullptr;
	}
	else
	{
		return;
	}
}

void Inventory::EraseTail()
{
	if (tailItem != nullptr)
	{
		Item* tempTailItem = tailItem;
		tailItem = tailItem->GetPrevItem();

		// IF the next item in the list before the tail
		// does not exist (list is now empty)*--
		if (tailItem == nullptr)
		{
			headItem = tailItem;
		}
		else
		{
			tailItem->SetNextItem(nullptr);
		}

		itemCount--;

		// Free memory from old, deleted 'tailItem' *--
		delete tempTailItem;
		tempTailItem = nullptr;
	}
	else
	{
		return;
	}
}

void Inventory::EraseAtPosition(int _inventoryPosition)
{
	int trueInventoryPosition = _inventoryPosition - 1;

	if (trueInventoryPosition < 0 || trueInventoryPosition > itemCount)
	{
		// THROW ERROR, POSITION SPECIFIED IS OUTSIDE OF INVENTORY BOUNDS *--
		throw "Error: Position must be between 1 and total item count + 1.";
	}

	if (trueInventoryPosition == 0)
	{
		// DELETE HEAD ITEM OF INVENTORY *--
		EraseHead();
		return;
	}

	if (trueInventoryPosition == itemCount)
	{
		// DELETE TAIL ITEM OF INVENTORY *--
		EraseTail();
		return;
	}

	// Set prev and next item pointers next to the item to delete,
	// and delete the item at the specified position *--
	Item* itemToDelete = GetItem(_inventoryPosition);
	Item* prevItem = itemToDelete->GetPrevItem();
	Item* nextItem = itemToDelete->GetNextItem();

	prevItem->SetNextItem(nextItem);
	nextItem->SetPrevItem(prevItem);

	delete itemToDelete;
	itemToDelete = nullptr;
	itemCount--;
}


void Inventory::EraseItem(Item* _item)
{
	if (_item == nullptr)
	{
		throw "Error: Cannot delete item, item was not found.\n\n";
	}

	Item* prevItem = _item->GetPrevItem();
	Item* nextItem = _item->GetNextItem();

	// Update previous item *--
	if (prevItem != nullptr)
	{
		prevItem->SetNextItem(nextItem);
	}
	else
	{
		
		headItem = nextItem;
	}

	// Update next item *--
	if (nextItem != nullptr)
	{
		nextItem->SetPrevItem(prevItem);
	}
	else
	{
		tailItem = prevItem;
	}

	delete _item;
	itemCount--;
}

void Inventory::EraseItem(int _id)
{
	Item* currentItem = FindItem(_id);
	
	if (currentItem == nullptr)
	{
		throw "Error: Item with specified ID does not exist.";
	}

	EraseItem(currentItem);
}

void Inventory::EraseItem(int _id, int _deleteAmount)
{
	Item* currentItem = FindItem(_id);
	
	if (currentItem == nullptr)
	{
		throw "Error: Item with specified ID does not exist.";
	}

	if (currentItem->GetQuantity() == _deleteAmount)
	{
		EraseItem(currentItem);
	}
	else if (currentItem->GetQuantity() > 1
		&& currentItem->GetQuantity() > _deleteAmount)
	{
		currentItem->SetQuantity(currentItem->GetQuantity() - _deleteAmount);
	}
	else
	{
		std::cout << "Error: Quantity of items is less than amount wanting to be deleted "
			<< "or you only have one of this item.\n";
	}
}

void Inventory::EraseItem(const std::string& _name)
{
	Item* currentItem = FindItem(_name);

	if (currentItem == nullptr)
	{
		throw "Error: Item with specified ID does not exist.";
	}
	
	EraseItem(currentItem);
}

void Inventory::EraseItem(const std::string& _name, int _deleteAmount)
{
	Item* currentItem = FindItem(_name);

	if (currentItem == nullptr)
	{
		throw "Error: Item with specified ID does not exist.";
	}

	if (currentItem->GetQuantity() == _deleteAmount)
	{
		EraseItem(currentItem);
	}
	else if (currentItem->GetQuantity() > 1
		&& currentItem->GetQuantity() > _deleteAmount)
	{
		currentItem->SetQuantity(currentItem->GetQuantity() - _deleteAmount);
	}
	else
	{
		std::cout << "Error: Quantity of items is less than amount wanting to be deleted "
			<< "or you only have one of this item.\n";
	}
}


Item* Inventory::GetHead() const
{
	return headItem;
}

Item* Inventory::GetTail() const
{
	return tailItem;
}

Item* Inventory::GetItem(int _inventoryPosition)
{
	int trueInventoryPosition = _inventoryPosition - 1;

	if (trueInventoryPosition < 0 || trueInventoryPosition > itemCount)
	{
		throw "Error: Position must be between 1 and total item count.";
	}

	if (trueInventoryPosition == 0) { return headItem; }
	if (trueInventoryPosition == itemCount) { return tailItem; }

	Item* currentItem;

	// If trying to retrieve from left hand side of inventory,
	// start traversing from 'headItem' *--
	if (trueInventoryPosition <= itemCount / 2)
	{
		currentItem = headItem;

		for (int i = 0; i < trueInventoryPosition; i++)
		{
			currentItem = currentItem->GetNextItem();
		}
	}
	// If trying to retrieve from right hand side of inventory,
	// start traversing from 'tailItem' *--
	else
	{
		currentItem = tailItem;

		for (int i = itemCount - 1; i > trueInventoryPosition; i--)
		{
			currentItem = currentItem->GetPrevItem();
		}
	}

	return currentItem;
}


Item* Inventory::FindItem(int _id)
{
	Item* currentItem = headItem;

	while (currentItem != nullptr)
	{
		if (currentItem->GetID() == _id) { return currentItem; }
		currentItem = currentItem->GetNextItem();
	}

	return nullptr;
}

Item* Inventory::FindItem(const std::string& _name)
{
	std::string normalizedSearchName = StringFormatter::NormalizeString(_name);
	std::string normalizedItemName = "";
	Item* currentItem = headItem;

	while (currentItem != nullptr)
	{
		normalizedItemName = StringFormatter::NormalizeString(currentItem->GetName());

		if (normalizedItemName == normalizedSearchName) { return currentItem; }
		currentItem = currentItem->GetNextItem();
	}

	return nullptr;
}


void Inventory::EditItem(Item* _item, const std::string& _newName, ItemType _newItemType, float _newPrice, int _newQuantity)
{
	if (_item == nullptr)
	{
		throw "Error: Cannot edit item, item was not found.";
	}
	
	_item->SetName(_newName);
	_item->SetItemType(_newItemType);
	_item->SetPrice(_newPrice);
	_item->SetQuantity(_newQuantity);
}

void Inventory::EditItem(int _id, const std::string& _newName, ItemType _newItemType,
						float _newPrice, int _newQuantity)
{
	Item* item = FindItem(_id);

	EditItem
	(
		item,
		_newName,
		_newItemType,
		_newPrice,
		_newQuantity
	);
}

void Inventory::EditItem(const std::string& _name, const std::string& _newName,
						ItemType _newItemType, float _newPrice, int _newQuantity)
{
	Item* item = FindItem(_name);

	EditItem
	(
		item,
		_newName,
		_newItemType,
		_newPrice,
		_newQuantity
	);
}


std::string Inventory::ItemTypeToString(Item* _item)
{
	return _item->PrintItemType();
}

std::string Inventory::ItemTypeToString(ItemType _itemType)
{
	switch (_itemType)
	{
	case (ItemType::Weapon):
		return "Weapon";
		break;
	case (ItemType::Armor):
		return "Armor";
		break;
	case (ItemType::Consumable):
		return "Consumable";
		break;
	case (ItemType::Utility):
		return "Utility";
		break;
	default:
		return "Other";
		break;
	}
}

ItemType Inventory::StringToItemType(const std::string& _itemTypeString)
{
	if (_itemTypeString == "weapon") { return ItemType::Weapon; }
	if (_itemTypeString == "armor") { return ItemType::Armor; }
	if (_itemTypeString == "consumable") { return ItemType::Consumable; }
	if (_itemTypeString == "utility") { return ItemType::Utility; }

	// If no item type detected, return 'Other' *--
	return ItemType::Other;
}


bool Inventory::LoadInventoryFile()
{
	// WINDOWS API LOAD FILE *--
	std::string inventoryFilePath = GetLoadInventoryFilePath();

	if (inventoryFilePath.empty())
	{
		std::cout << "Error: Load file path is empty.\n";
		return false;
	}

	// GET DATA FROM FILE AND CREATE ITEMS FOR INVENTORY LIST *--
	std::ifstream inventoryFile(inventoryFilePath);

	if (!inventoryFile.is_open())
	{
		std::cout << "Error: Could not open inventory file for loading.\n";
		return false;
	}

	std::string txtFileLine;

	// Read 'header' line of .txt file and ignore it
	// (don't do anything with it...) *--
	std::getline(inventoryFile, txtFileLine);

	ClearInventory();
	int itemID = 1;

	// Iterate through 'inventoryFile' .txt lines
	// and gather item data *--
	while (std::getline(inventoryFile, txtFileLine))
	{
		Item* item = CreateItemFromFile(txtFileLine,itemID);

		if (item != nullptr)
		{
			InsertTail(item);
		}
		else
		{
			std::cout << "Failed to add item to inventory...\n";
		}

		itemID++;
	}

	std::cout << "Inventory successfully loaded.\n\n";
	return true;
}

bool Inventory::SaveInventoryFile()
{
	std::string inventoryFilePath = GetSaveInventoryFilePath();

	if (inventoryFilePath.empty())
	{
		std::cout << "Error: Save file path is empty.\n";
		return false;
	}

	std::ofstream inventorySaveFile(inventoryFilePath);

	if (!inventorySaveFile.is_open())
	{
		std::cout << "Error: Could not open inventory file for saving.\n";
		return false;
	}

	// Write header to .txt file *--
	inventorySaveFile << "NAME // TYPE // PRICE // QUANTITY\n";

	// Write each item to .txt file *--
	Item* currentItem = headItem;

	while (currentItem != nullptr)
	{
		inventorySaveFile << currentItem->GetName() << " // "
			<< ItemTypeToString(currentItem) << " // "
			<< currentItem->GetPrice() << " // "
			<< currentItem->GetQuantity() << '\n';

		currentItem = currentItem->GetNextItem();
	}

	inventorySaveFile.close();
	std::cout << "Inventory successfully saved.\n\n";
	return true;
}

void Inventory::DisplayInventory() const
{
	Item* currentItem = headItem;

	while (currentItem != nullptr)
	{
		std::cout << currentItem->GetName() << ":\n"
			<< "ID: " << currentItem->GetID() << '\n'
			<< "Type: " << currentItem->PrintItemType() << '\n'
			<< "Quantity: " << currentItem->GetQuantity() << '\n'
			<< "Price: " << currentItem->GetPrice() << "\n\n";
		currentItem = currentItem->GetNextItem();
	}

	switch (itemCount)
	{
	case (0):
		std::cout << "You have no items in your inventory.\n\n";
		break;
	case (1):
		std::cout << "You have 1 item in your inventory.\n\n";
		break;
	default:
		std::cout << "You have " << itemCount << " items in your inventory.\n\n";
		break;
	}
}

int Inventory::GetItemCount() const
{
	return itemCount;
}
