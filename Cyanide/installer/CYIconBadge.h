//
//  CYIconBadge.h
//  Cyanide
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

UIImage *CYIconBadgeImage(NSString *sfSymbol, UIColor *color, CGFloat size);
// Badge bitmaps are drawn for table cells, so the same few images were rendered
// again for every cell on every reload. This returns the cached image for
// (style, symbol, colour, size, scale) and calls `render` only on a miss, once
// for light and once for dark: the image follows the appearance of the view
// that shows it. Main thread, like the drawing itself.
UIImage *CYIconBadgeCached(NSString *style, NSString *_Nullable sfSymbol, UIColor *color, CGFloat size,
                           UIImage * (NS_NOESCAPE ^render)(void));
UIColor *CYSpectrumColor(NSUInteger index);
UIView *CYSectionHeaderView(NSString *title);

// A screen's main button: 50 pt high (kCYMainButtonHeight), a capsule, 17 pt
// semibold. `floating`: over content that scrolls under it, so it is glass on
// iOS 26 and later. While its action runs a CYFillBar can take its place.
extern const CGFloat kCYMainButtonHeight;
UIColor *CYMainButtonTextColor(void);   // on the app's color, which is a bright one in dark mode
UIButtonConfiguration *CYMainButtonConfiguration(NSString *_Nullable title, BOOL floating);

// For a change of a whole screen: a picture of how `view` looked fades out over
// the changes. They are laid out before, so nothing in them flies into place,
// as it does when a new screen gets its first layout inside an animation.
void CYFadeToChanges(UIView *view, void (NS_NOESCAPE ^changes)(void), void (^_Nullable completion)(void));

// Navigation bar that widens the content inset on root (tab) screens so the
// large title and the integrated search bar line up with the app's inset-grouped
// cards, consistently across every tab. It uses ONLY the public
// directionalLayoutMargins API (not the earlier private-view title hack), and
// leaves pushed screens — the ones with a back button — at the standard inset.
@interface CYNavigationBar : UINavigationBar
@end

NS_ASSUME_NONNULL_END
