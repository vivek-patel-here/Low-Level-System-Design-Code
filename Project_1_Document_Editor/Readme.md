# Document Editor

## Requirements

### Functional Requirements
- User should be able to create a Document.
- User should be able to insert text and Images .
- System should support saving Document. 

### Non Functional Requirement
- System should be highly clean and maintainable.
- System shoudl be highly scalable :- 
    - Supporting various persistent method.
    - Supporting various other type of Elements like  video , table etc.


## Core Entities
- Identifying core entities :
    - Document
    - DocumentElement : ParagraphElements , ImageElement
    - Persistance strategy : File_Persistance , DB_Persistance ,

## Design Patterns
- Identifying the suitable design pattern per functionalities :
    - Document Element : Bridge Design pattern
    - Persistance Strategy : Strategy Design Pattern 
    - Document Editor : Facade Design Pattern 


## UML Diagram
![UML Diagram](uml.png)