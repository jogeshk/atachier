"""
Core document page model for Atachier.
"""

from __future__ import annotations

from dataclasses import dataclass, field

from atachier.core.element import DocumentElement
from atachier.core.exceptions import ValidationError


@dataclass(slots=True)
class DocumentPage:
    """
    A single page in a Atachier document.
    """

    number: int
    width: float
    height: float
    elements: list[DocumentElement] = field(default_factory=list)

    def __post_init__(self) -> None:
        if isinstance(self.number, bool) or not isinstance(
            self.number,
            int,
        ):
            raise ValidationError(
                "Page number must be an integer."
            )

        if self.number < 1:
            raise ValidationError(
                "Page number must be greater than or equal to 1."
            )

        if self.width < 0:
            raise ValidationError(
                "Page width cannot be negative."
            )

        if self.height < 0:
            raise ValidationError(
                "Page height cannot be negative."
            )

        if not isinstance(self.elements, list):
            raise ValidationError(
                "elements must be a list."
            )

        for element in self.elements:
            self._validate_element(element)

    def _validate_element(
        self,
        element: DocumentElement,
    ) -> None:
        if not isinstance(element, DocumentElement):
            raise ValidationError(
                "Page elements must be DocumentElement instances."
            )

        if element.page_number != self.number:
            raise ValidationError(
                "Element page_number must match its containing page."
            )

    def add_element(
        self,
        element: DocumentElement,
    ) -> None:
        """
        Add an element to this page.

        Element IDs must be unique within the page.
        """
        self._validate_element(element)

        if any(existing.id == element.id for existing in self.elements):
            raise ValidationError(
                f"Duplicate element id: {element.id!r}"
            )

        self.elements.append(element)