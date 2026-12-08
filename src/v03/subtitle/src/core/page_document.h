#ifndef QUIREWISE_MEDIA_PAGE_DOCUMENT_INTERNAL_H
#define QUIREWISE_MEDIA_PAGE_DOCUMENT_INTERNAL_H

#include "quirewise/types/page.h"

int qwmedia_page_document_from_document(const QwPageDocument *source,
                                      QwPageDocument *out_page_document);
int qwmedia_page_document_validate(const QwPageDocument *document);
void qwmedia_page_document_dispose(QwPageDocument *document);
int qwmedia_page_document_acquire(const QwPageDocument *document,
                             size_t index,
                             QwPageImage *out_page);
void qwmedia_page_document_release(const QwPageDocument *document,
                              QwPageImage *page);

#endif
