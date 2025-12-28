
#include <nano.h>

NANODEF Node *NodeNew(void) {
  Node *np = malloc(sizeof(Node));
  if (!np)
    dbglog(NANOLOG_PANIC, "%s", "malloc error");
  np->back = NULL;
  np->next = NULL;
  np->data = NULL;
  return np;
}

NANODEF void *NodeFree(Node *np) {
  void *p = np->data;
  free(np);
  return p;
}

NANODEF LinkedList *LinkedInit(void) {
  LinkedList *list = malloc(sizeof(LinkedList));
  if (!list)
    return NULL;

  list->first = NULL;
  list->last = NULL;
  list->size = 0;
  return list;
}

NANODEF NanoResult LinkedPush(LinkedList *list, void *data) {

  Node *oldLast = list->last;
  Node *newlast = NodeNew();
  if (!newlast)
    return NANO_ERROR;
  newlast->data = data;

  if (LinkedIsEmpty(list)) {
    list->last = newlast;
    list->first = newlast;
    list->size++;
    return NANO_OK;
  }

  oldLast->next = newlast;
  newlast->back = oldLast;

  list->last = newlast;
  list->size++;

  return NANO_OK;
}

NANODEF Node *LinkedPop(LinkedList *list) {
  if (LinkedIsEmpty(list))
    return NULL;
  Node *ret = list->last;
  Node *back = (Node *)ret->back;

  if (!back) { // there is only one
    list->first = NULL;
    list->size--;
    list->last = back;
    return ret;
  }

  back->next = NULL;
  list->last = back;
  list->size--;

  ret->back = NULL;
  ret->next = NULL;
  return ret;
}

NANODEF Node *LinkedGet(LinkedList *list, int pos) {
  if (pos >= list->size) {
    dbglog(NANOLOG_ERROR, "%s", "index overflow");
    return NULL;
  }
  Node *np = (Node *)list->first;
  for (int i = 0; i < pos; i++)
    np = (Node *)np->next;

  return np;
}

NANODEF void *LinkedRemove(LinkedList *list, int pos) {
  if (pos >= list->size)
    return NULL;

  Node *np = (Node *)list->first;

  for (int i = 0; i < pos; i++)
    np = (Node *)np->next;

  if (list->size == 1) {
    list->first = NULL;
    list->last = NULL;
  } else

      if (np == list->first) {
    np->next->back = NULL;
    list->first = np->next;
  } else

      if (np == list->last) {
    np->back->next = NULL;
    list->last = np->back;
  } else {

    np->back->next = np->next;
    np->next->back = np->back;
  }

  void *ret = NodeFree(np);
  list->size--;
  return ret;
}

NANODEF NanoResult LinkedFlush(LinkedList *list, void (*dataFree)(void *)) {
  Node *cur = (Node *)list->last;
  while (cur) {
    Node *next = (Node *)cur->back;
    void *data = NodeFree(cur);
    if (dataFree)
      dataFree(data);
    cur = next;
  }
  list->first = NULL;
  list->last = NULL;
  list->size = 0;
  return NANO_OK;
}

NANODEF bool LinkedIsEmpty(LinkedList *list) {
  return list->size == 0 ? true : false;
}

NANODEF int LinkedLen(LinkedList *list) { return list->size; }
