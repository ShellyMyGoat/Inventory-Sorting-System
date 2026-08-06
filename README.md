# Inventory Sorting System

## Overview
Developed for a school assignment as a showcase of core software engineering fundamentals,
this project is a robust inventory management and item sorting system.

It demonstrates the practical application of Object-Oriented Programming (OOP), dynamic data handling,
and algorithmic optimization to efficiently manage virtual item arrays.

**Key Features:**
* Add, remove, and query items within a dynamic inventory structure.
* Custom sorting algorithms organized by item attributes (e.g., ID, name, value, weight).
* Clean, modular code architecture emphasizing reusability and debugging best practices.

---

## Tech Stack
* **Language:** C++
* **Development Environment:** Visual Studio
* **Version Control:** Git

---

## 🏗 Core Architecture
The system is built to ensure the codebase remains scalable, utilizing a clear separation of logic.

* **`Item` Class:** The base data model containing the attributes of an object (e.g., name, value, weight).
* **`Inventory` System:** Handles the collection of items and performs validation checks before adding or removing elements.
* **`Sorting` Algorithms:** Implements highly optimized logic to organize the inventory array based on user input.

### Code Sample
Here is a brief look at the implementation of the sorting function:

```QuickSort.cpp
void QuickSort::Sort(Item* _firstItem, Item* _lastItem,
						bool (*_compare)(Item*, Item*), SortType _sortType)
{
	// Don't try to sort IF list is empty/only one item exists *--
	if (_firstItem == nullptr || _lastItem == nullptr || _firstItem == _lastItem ||
		_firstItem == _lastItem->GetNextItem())
	{
		return;
	}

	// QUICKSORT PARTITION... *--
	Item* pivotItem = QuickSort::Partition(_firstItem, _lastItem, _compare, _sortType);
	
	// Sort left subset of items that are < 'pivotItem'
	// IF left subset contains more than one item *--
	if (pivotItem != nullptr)
	{
		Item* prevPivotItem = pivotItem->GetPrevItem();

		if (prevPivotItem != nullptr && prevPivotItem->GetPrevItem() != nullptr)
		{
			QuickSort::Sort(_firstItem, prevPivotItem, _compare, _sortType);
		}
	}

	// Sort right subset of items that are > 'pivotItem'
	// IF right subset contains more than one item *--
	if (pivotItem != nullptr)
	{
		Item* nextPivotItem = pivotItem->GetNextItem();

		if (nextPivotItem != nullptr && nextPivotItem->GetNextItem() != nullptr)
		{
			QuickSort::Sort(nextPivotItem, _lastItem, _compare, _sortType);
		}
	}
}
