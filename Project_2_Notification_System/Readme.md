# Notification System

## Requirements

### Functional Requirements
- Must Support various Notification Channels like SMS , Email and Pop-up.
- Must Support Various Notification Types such as Reminder , Alert and Promotional Notification.
- Notifications must support template like adding timestamp , Or Company Greeting and regrads etc. , or Signature.
- All the subscribers should be notified  automatically.
- Add a logger feature that logs all the notifications.

### Non Functional Requirements
- System should be highly Scalable 
- System should follow plug and Play Model.
- System should highly extendible.


## Core Entities
- Notification Service
- Notifications
- Notification Subscriber

## Design Pattern Used 
- Support various Channels like SMS , Email , push : Strategy Design Pattern
- Support Various Types like remainder , alert or promotional : Bridge design Pattern
- timeStamp , or signature template : Decorator Design Pattern
- Subscriber should be notified automatically : Observer Design Pattern
- Plug and Play  : Singleton Design Pattern by maintaining a Singleton Notification Service.
- Logger : Singleton Logger.

## UML

![Uml Diagram](uml.png)



